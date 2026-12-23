/* nitro/wm_state.h: wireless, what the program may ask.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_WM_STATE_H_
#define NITRO_WM_STATE_H_

#ifdef __cplusplus
extern "C" {
#endif

int WM_Finish(void);
int WM_GetAID(void);
int WM_GetAllowedChannel(void);
unsigned short WM_GetDispersionScanPeriod(void);
int WM_ReadStatus(void *status);

#ifdef __cplusplus
}
#endif

#endif
