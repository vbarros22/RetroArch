/* TEMP: per-frame time profile for the Wii U port. Revert before a
 * release. Sums, in microseconds, the time spent in audio writes and
 * in video_driver_frame() inside each core_run(); runloop.c logs them. */
#ifndef WIIU_PROF_H__
#define WIIU_PROF_H__

#if defined(WIIU)
#include <retro_common_api.h>
#include <features/features_cpu.h>

RETRO_BEGIN_DECLS
extern retro_time_t wiiu_prof_audio_us;
extern retro_time_t wiiu_prof_video_us;
extern retro_time_t wiiu_prof_input_us;
/* Start and end of the last core_run(), for the main loop's split */
extern retro_time_t wiiu_prof_run_t0;
extern retro_time_t wiiu_prof_run_t1;
RETRO_END_DECLS
#define WIIU_PROF 1
#endif

#endif
