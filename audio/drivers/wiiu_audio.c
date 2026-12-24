/*  RetroArch - A frontend for libretro.
 *  Copyright (C) 2014-2017 - Ali Bouhlel
 *  Copyright (C) 2016-2017 - FIX94
 *
 *  RetroArch is free software: you can redistribute it and/or modify it under the terms
 *  of the GNU General Public License as published by the Free Software Found-
 *  ation, either version 3 of the License, or (at your option) any later version.
 *
 *  RetroArch is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
 *  without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 *  PURPOSE.  See the GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along with RetroArch.
 *  If not, see <http://www.gnu.org/licenses/>.
 */

#include <string.h>
#include <malloc.h>
#include <stdint.h>

#include <retro_atomic.h>

#include <coreinit/spinlock.h>
#include <coreinit/cache.h>
#include <coreinit/thread.h>
#include <coreinit/event.h>
#include <coreinit/time.h>
#include <sndcore2/core.h>
#include <sndcore2/device.h>
#include <sndcore2/ra_multivoice.h>

#include "../../os/wiiu/wiiu_dbg.h"
#include "../../os/wiiu/system/memory.h"

#include "../audio_driver.h"

typedef struct
{
   AXMVoice* mvoice;
   uint16_t* buffer_l;
   uint16_t* buffer_r;
   /* Signalled by the AX frame callback every 3 ms, so a waiter sleeps
    * a frame at a time instead of yielding in a loop. */
   OSEvent frame_event;
   uint32_t pos;
   /* Frames in the ring not yet played. The writer adds what it wrote
    * and the frame callback takes away what the voice played, each in
    * one atomic step, from different threads; everything else reads
    * it. No lock: the callback runs every 3 ms and must not find
    * interrupts off for a writer's sake. */
   retro_atomic_int_t written;
   /* Frames the voice has played since it started, for the sink rate
    * estimate, and the times it was stopped for want of audio. Only
    * the frame callback writes them. One word each, which is all the
    * interface reports and all this CPU moves in one piece. */
   retro_atomic_size_t consumed;
   retro_atomic_size_t underruns;
   /* Rate the ring is written at. AX mixes at 48 kHz; any other rate is
    * converted by the DSP's sample rate converter, so the frontend need
    * not resample (e.g. 44.1 kHz PlayStation audio). */
   uint32_t rate;
   /* Remainder of rate * AX_AUDIO_SAMPLE_COUNT / 48000 between frame
    * callbacks; only the callback touches it. */
   uint32_t step_acc;
   /* Ring length in frames, sized from the requested latency */
   uint32_t count;
   bool nonblock;
} ax_audio_t;

/* Ring length: 6144 frames (128 ms) whatever latency is asked for;
 * 64 ms underran under PCSX ReARMed. */
#define AX_AUDIO_COUNT_MIN          6144
#define AX_AUDIO_COUNT_MAX          6144

#define AX_AUDIO_SAMPLE_COUNT       144                         /* 3ms */
#define AX_AUDIO_SAMPLE_MIN         (AX_AUDIO_SAMPLE_COUNT * 3) /* 9ms */
#define AX_AUDIO_SAMPLE_LOAD        (AX_AUDIO_SAMPLE_COUNT * 10)/* 30ms */
#define AX_AUDIO_MAX_FREE(ax)       ((ax)->count - (AX_AUDIO_SAMPLE_COUNT * 2))
/* Bound on a wait for the frame callback to free room: one wait, in
 * microseconds, and how many before the caller gets the pass back. */
/* The frame callback signals frame_event every 3 ms whether the voice
 * runs or not, so a plain wait always returns. No timed wait: TEMP test,
 * NFS III froze core 1 (alarms stopped) inside OSWaitEventWithTimeout. */
#define AX_AUDIO_WAIT_LAPS   8
#define AX_AUDIO_RATE               48000

#if 0
#define ax_audio_ticks_to_samples(ticks)     (((ticks) * 64) / 82875)
#define ax_audio_samples_to_ticks(samples)   (((samples) * 82875) / 64)
#endif

/* written as the unsigned count the arithmetic below is done in. */
static uint32_t ax_audio_written(ax_audio_t *ax)
{
   return (uint32_t)retro_atomic_load_acquire_int(&ax->written);
}

/* TEMP: breadcrumbs read by the PCSX watchdog on a freeze */
volatile uint32_t wiiu_crumb, wiiu_crumb_ax;
#define WIIU_CRUMB(n) (wiiu_crumb = (n))

static volatile ax_audio_t *wiiu_cb_ax = NULL;
void wiiu_ax_callback(void)
{
   ax_audio_t *ax = NULL;
   wiiu_crumb_ax++;
   /*possibly called before unregister */
   if (!wiiu_cb_ax)
      return;

   ax = (ax_audio_t*)wiiu_cb_ax;

   if (AXIsMultiVoiceRunning(ax->mvoice))
   {
      /* Input frames the voice took this 3 ms frame: AX_AUDIO_SAMPLE_COUNT
       * at 48 kHz, proportionally fewer through the rate converter. */
      uint32_t step;
      ax->step_acc += AX_AUDIO_SAMPLE_COUNT * ax->rate;
      step          = ax->step_acc / AX_AUDIO_RATE;
      ax->step_acc %= AX_AUDIO_RATE;
      /* Buffer underrun, stop playback to let it fill up */
      if (ax_audio_written(ax) < AX_AUDIO_SAMPLE_MIN)
      {
         AXSetMultiVoiceState(ax->mvoice, AX_VOICE_STATE_STOPPED);
         retro_atomic_fetch_add_size(&ax->underruns, 1);
      }
      retro_atomic_fetch_sub_int(&ax->written, (int)step);
      /* Only here, where the voice is running and a frame of our
       * audio has actually gone: a stopped voice is not taking
       * anything, and a count that ran on regardless would report
       * the device consuming audio it never played. The estimator
       * discards windows that stall, which is the right reading of
       * a voice that stopped. */
      retro_atomic_fetch_add_size(&ax->consumed, step);
   }
   OSSignalEvent(&ax->frame_event);
}

/* Frames the voice has played since it started.
 *
 * The AX frame callback fires every 3 ms and takes AX_AUDIO_SAMPLE_COUNT
 * frames when the voice is running, so counting them counts device time
 * - JACK's shape rather than ALSA's, with no queue to subtract. */
static size_t ax_audio_frames_consumed(void *data) __attribute__((unused));
static size_t ax_audio_frames_consumed(void *data)
{
   ax_audio_t *ax  = (ax_audio_t*)data;
   if (!ax)
      return 0;
   return retro_atomic_load_acquire_size(&ax->consumed);
}

static void* ax_audio_init(const char* device, unsigned rate, unsigned latency,
      unsigned *new_rate)
{
   AXVoiceOffsets offsets[2];
   u16 setup_buf[0x30] = {0};
   setup_buf[0x25]     = 2; /* we request 2 channels */
   AXInitParams init   = {AX_INIT_RENDERER_48KHZ};
   AXVoiceVeData ve    = {0x8000, 0};
   ax_audio_t* ax      = (ax_audio_t*)calloc(1, sizeof(ax_audio_t));

   if (!ax)
      return NULL;

   AXInitWithParams(&init);

   AXAcquireMultiVoice(31, NULL, 0, setup_buf, &ax->mvoice);

   if (!ax->mvoice || ax->mvoice->channels != 2)
   {
      free(ax);
      return NULL;
   }

   ax->rate = (rate >= 22050 && rate <= AX_AUDIO_RATE) ? rate : AX_AUDIO_RATE;
   ax->count = (uint32_t)(((uint64_t)ax->rate * latency / 1000 + 63) & ~63u);
   if (ax->count < AX_AUDIO_COUNT_MIN)
      ax->count = AX_AUDIO_COUNT_MIN;
   else if (ax->count > AX_AUDIO_COUNT_MAX)
      ax->count = AX_AUDIO_COUNT_MAX;

   ax->buffer_l              = MEM1_alloc(ax->count << 1, 0x100);
   ax->buffer_r              = MEM1_alloc(ax->count << 1, 0x100);
   if (!ax->buffer_l || !ax->buffer_r)
   {
      MEM1_free(ax->buffer_l);
      MEM1_free(ax->buffer_r);
      AXFreeMultiVoice(ax->mvoice);
      free(ax);
      return NULL;
   }
   memset(ax->buffer_l,0,ax->count << 1);
   memset(ax->buffer_r,0,ax->count << 1);
   DCFlushRange(ax->buffer_l,ax->count << 1);
   DCFlushRange(ax->buffer_r,ax->count << 1);

   /* shared by both voices */
   offsets[0].currentOffset  = 0;
   offsets[0].loopOffset     = 0;
   offsets[0].endOffset      = ax->count - 1;
   offsets[0].loopingEnabled = AX_VOICE_LOOP_ENABLED;
   offsets[0].dataType       = AX_VOICE_FORMAT_LPCM16;
   memcpy(&offsets[1], &offsets[0], sizeof(AXVoiceOffsets));

   /* different buffers per voice */
   offsets[0].data           = ax->buffer_l;
   offsets[1].data           = ax->buffer_r;
   AXSetMultiVoiceOffsets(ax->mvoice, offsets);

   /* Take the requested rate when it is a sane one and let the DSP
    * convert it to the 48 kHz mix; otherwise write at 48 kHz. */
   ax->step_acc = 0;
   if (ax->rate != AX_AUDIO_RATE)
   {
      AXSetMultiVoiceSrcType(ax->mvoice, AX_VOICE_SRC_TYPE_LINEAR);
      AXSetMultiVoiceSrcRatio(ax->mvoice, (float)ax->rate / (float)AX_AUDIO_RATE);
   }
   else
   {
      AXSetMultiVoiceSrcType(ax->mvoice, AX_VOICE_SRC_TYPE_NONE);
      AXSetMultiVoiceSrcRatio(ax->mvoice, 1.0f);
   }

   AXSetMultiVoiceVe(ax->mvoice, &ve);

   AXSetMultiVoiceDeviceMix(ax->mvoice, AX_DEVICE_TYPE_DRC, 0, 0, 0x8000, 0);
   AXSetMultiVoiceDeviceMix(ax->mvoice, AX_DEVICE_TYPE_TV, 0, 0, 0x8000, 0);

   AXSetMultiVoiceState(ax->mvoice, AX_VOICE_STATE_STOPPED);

   ax->pos                   = 0;
   retro_atomic_int_init(&ax->written, 0);
   retro_atomic_size_init(&ax->consumed, 0);
   retro_atomic_size_init(&ax->underruns, 0);
   *new_rate                 = ax->rate;

   OSInitEvent(&ax->frame_event, FALSE, OS_EVENT_MODE_AUTO);

   wiiu_cb_ax                = ax;
   AXRegisterFrameCallback(wiiu_ax_callback);

   return ax;
}

static void ax_audio_free(void* data)
{
   ax_audio_t* ax = (ax_audio_t*)data;
   wiiu_cb_ax     = NULL;

   AXRegisterFrameCallback(NULL);
   AXFreeMultiVoice(ax->mvoice);
   AXQuit();

   MEM1_free(ax->buffer_l);
   MEM1_free(ax->buffer_r);
   free(ax);
}

static bool ax_audio_stop(void* data)
{
   ax_audio_t* ax = (ax_audio_t*)data;

   AXSetMultiVoiceState(ax->mvoice, AX_VOICE_STATE_STOPPED);
   return true;
}

static int ax_audio_limit(const ax_audio_t *ax, int in)
{
	if (in < 0)
		in += (int)ax->count;
	else if (in >= (int)ax->count)
		in -= (int)ax->count;
	return in;
}

static bool ax_audio_start(void* data, bool is_shutdown)
{
   /* Prevents restarting audio when the menu
    * is toggled off on shutdown */
   if (!is_shutdown)
   {
      ax_audio_t* ax   = (ax_audio_t*)data;
      uint32_t written = ax_audio_written(ax);
      /* Set back to playing on enough buffered data */
      if (written > AX_AUDIO_SAMPLE_LOAD)
      {
         AXSetMultiVoiceCurrentOffset(ax->mvoice,
               ax_audio_limit(ax, ax->pos - written));
         AXSetMultiVoiceState(ax->mvoice, AX_VOICE_STATE_PLAYING);
      }
   }

   return true;
}

static ssize_t ax_audio_write_impl(void* data, const void* buf, size_t len);
static ssize_t ax_audio_write(void* data, const void* buf, size_t len)
{
   ssize_t r;
   WIIU_CRUMB(20);
   r = ax_audio_write_impl(data, buf, len);
   WIIU_CRUMB(21);
   return r;
}

static ssize_t ax_audio_write_impl(void* data, const void* buf, size_t len)
{
   size_t count_avail  = 0;
   ax_audio_t *ax      = (ax_audio_t*)data;
   const uint16_t *src = buf;
   size_t count        = len >> 2;
   uint32_t written;

   if (!len || (len & 0x3))
      return 0;

   if (count > AX_AUDIO_MAX_FREE(ax))
      count            = AX_AUDIO_MAX_FREE(ax);

   written             = ax_audio_written(ax);
   count_avail         = (
         (written > AX_AUDIO_MAX_FREE(ax))
         ? 0
         : (AX_AUDIO_MAX_FREE(ax) - written));

   if (ax->nonblock)
   {
      /* Not enough available for 3ms of data */
      if (count_avail < AX_AUDIO_SAMPLE_COUNT)
         count = 0;
   }
   else if (count_avail < count)
   {
      /* Sync, wait for free memory. The AX frame callback frees a
       * frame's worth and signals frame_event each frame; wait on that
       * rather than yield-spin, and bound it - a voice that reports
       * running while its callback has stopped freed nothing, and the
       * spin never ended. The write then takes what room there is. */
      int laps = AX_AUDIO_WAIT_LAPS;
      while (AXIsMultiVoiceRunning(ax->mvoice) && (count_avail < count))
      {
         WIIU_CRUMB(22);
         OSWaitEvent(&ax->frame_event);
         WIIU_CRUMB(23);
         written     = ax_audio_written(ax);
         count_avail = (written > AX_AUDIO_MAX_FREE(ax) ? 0 : (AX_AUDIO_MAX_FREE(ax) - written));
         if (--laps < 0)
            break;
      }
   }

   /* Over available space, do as much as possible */
   if (count > count_avail)
      count = count_avail;

   /* make sure we have input size */
   if (count > 0)
   {
      size_t i;
      /* write in new data */
      size_t start_pos    = ax->pos;
      int flush_p2_needed = 0;
      int flush_p2        = 0;

      for (i = 0; i < (count << 1); i += 2)
      {
         ax->buffer_l[ax->pos] = src[i];
         ax->buffer_r[ax->pos] = src[i + 1];
         ax->pos               = ax_audio_limit(ax, ax->pos + 1);

         /* wrapped around, make sure to store cache */
         if (ax->pos == 0)
         {
            flush_p2_needed = 1;
            flush_p2        = ((count << 1) - i);
            DCStoreRangeNoSync(ax->buffer_l + start_pos,
                  (ax->count - start_pos) << 1);
            DCStoreRangeNoSync(ax->buffer_r + start_pos, (ax->count - start_pos) << 1);
         }
      }

      /* standard cache store case */
      if (!flush_p2_needed)
      {
         DCStoreRangeNoSync(ax->buffer_l + start_pos, count << 1);
         DCStoreRange(ax->buffer_r + start_pos, count << 1);
      }
      /* store the rest after wrap */
      else if (flush_p2 > 0)
      {
         DCStoreRangeNoSync(ax->buffer_l, flush_p2);
         DCStoreRange(ax->buffer_r, flush_p2);
      }

      /* add in new audio data: after the cache stores above, so a
       * frame the callback counts as there is there to be played */
      retro_atomic_fetch_add_int(&ax->written, (int)count);
   }

   /* Possibly buffer underrun
    *
    * checks if it can be started
    */
   if (!AXIsMultiVoiceRunning(ax->mvoice))
      ax_audio_start(ax, false);

   /* return what was actually copied */
   return (count << 2);
}

static bool ax_audio_alive(void* data)
{
   ax_audio_t* ax = (ax_audio_t*)data;
   return AXIsMultiVoiceRunning(ax->mvoice);
}

static void ax_audio_set_nonblock_state(void* data, bool state)
{
   ax_audio_t* ax = (ax_audio_t*)data;

   if (ax)
      ax->nonblock = state;
}

static bool ax_audio_use_float(void* data) { return false; }

static size_t ax_audio_write_avail(void* data)
{
   ax_audio_t* ax = (ax_audio_t*)data;
   size_t ret = ax->count - ax_audio_written(ax);
   return (ret < AX_AUDIO_SAMPLE_COUNT ? 0 : ret * 2 * sizeof(int16_t));
}

/* Sleep on the frame event until at least len samples are free below
 * the load limit, in the units write_avail() reports, len capped at
 * half the ring so the wait always ends. Returns the free space then;
 * with the voice stopped, whatever room there is right away. */
static size_t ax_audio_wait_writable(void* data, size_t len)
{
   ax_audio_t* ax = (ax_audio_t*)data;
   size_t avail;
   uint32_t written;
   int laps       = AX_AUDIO_WAIT_LAPS;
   /* len arrives in bytes; the count is kept in frames of int16
    * stereo, four bytes each. */
   size_t want    = len / (2 * sizeof(int16_t));

   if (want > AX_AUDIO_MAX_FREE(ax) / 2)
      want = AX_AUDIO_MAX_FREE(ax) / 2;

   for (;;)
   {
      written = ax_audio_written(ax);
      avail   = (written > AX_AUDIO_MAX_FREE(ax))
            ? 0 : (AX_AUDIO_MAX_FREE(ax) - written);
      if (avail >= want)
         return avail * 2 * sizeof(int16_t);
      /* A stopped voice drains nothing, so waiting on it would never
       * free room. It is stopped at startup and after an underrun until
       * write() has buffered AX_AUDIO_SAMPLE_LOAD frames: report what
       * room there is so the caller keeps filling the ring (returning 0
       * here starved the threaded pipeline, and the voice never
       * started), and start the voice once enough is buffered. */
      if (!AXIsMultiVoiceRunning(ax->mvoice))
      {
         ax_audio_start(ax, false);
         if (!AXIsMultiVoiceRunning(ax->mvoice))
            return avail * 2 * sizeof(int16_t);
      }
      /* Timed and capped: a callback that has stopped hands the pass
       * back as no space coming from this call. */
      WIIU_CRUMB(24);
      OSWaitEvent(&ax->frame_event);
      WIIU_CRUMB(25);
      if (--laps < 0)
         break;
   }
   return 0;
}

/* Both in bytes of int16 stereo, as the interface asks: written counts
 * frames, a frame per four bytes. They were reported in frames. */
static size_t ax_audio_buffer_size(void* data)
{
   ax_audio_t* ax = (ax_audio_t*)data;
   return ax->count * 2 * sizeof(int16_t);
}

static size_t ax_audio_underruns(void *data)
{
   ax_audio_t *ax = (ax_audio_t*)data;

   if (!ax)
      return 0;
   return retro_atomic_load_acquire_size(&ax->underruns);
}

audio_driver_t audio_ax =
{
   ax_audio_init,
   ax_audio_write,
   ax_audio_stop,
   ax_audio_start,
   ax_audio_alive,
   ax_audio_set_nonblock_state,
   ax_audio_free,
   ax_audio_use_float,
   "AX",
   NULL, /* device_list_new */
   NULL, /* device_list_free */
   ax_audio_write_avail,
   ax_audio_buffer_size,
   NULL, /* write_raw */
   ax_audio_wait_writable,
   /* No frames_consumed: the AX clock is exact, and the count stops
    * while the voice is stopped after an underrun, so the sink-rate
    * estimator read a slow game as a slow device (-70% on Tekken 3)
    * and starved the voice further. */
   NULL, /* frames_consumed */
   ax_audio_underruns
};
