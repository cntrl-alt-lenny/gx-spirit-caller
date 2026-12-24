/* nitro/wcm.h: the Wi-Fi connection manager.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_WCM_H_
#define NITRO_WCM_H_

#ifdef __cplusplus
extern "C" {
#endif

void WcmSetPhase(int phase);
void *WCMi_GetSystemWork(void);
int WCM_GetPhase(void);
void WcmWmReset(void);

#ifdef __cplusplus
}
#endif

#endif
