/* nitro/wm.h: wireless, inner functions.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_WM_H_
#define NITRO_WM_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The checks return 0 when all is well, else an error number. */
int WMi_CheckInitialized(void);
int WMi_CheckIdle(void);
/* `count` states follow; one of them must be the present one. */
int WMi_CheckStateEx(int count, ...);
void *WMi_GetSystemWork(void);

#ifdef __cplusplus
}
#endif

#endif
