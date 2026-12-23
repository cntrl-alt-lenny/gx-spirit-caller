/* nitro/pm.h: power.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_PM_H_
#define NITRO_PM_H_

#ifdef __cplusplus
extern "C" {
#endif

int PM_SetLCDPower(int on);
void PMi_SendPxiData(int data);
int PMi_Lock(void);
void PMi_WaitBusy(void);

#ifdef __cplusplus
}
#endif

#endif
