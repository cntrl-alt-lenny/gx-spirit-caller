#ifndef GAME_WM_OPERATIONS_H_
#define GAME_WM_OPERATIONS_H_

#include "../game/wireless_library.h"

/* Control the radio and exchange shared data with other consoles. */

extern int WM_Disable(WmCallback callback);
extern int WM_Enable(WmCallback callback);
extern int WM_EndDCF(WmCallback callback);
extern int WM_EndDataSharing(WmDataSharing *sharing);
extern int WM_EndScan(WmCallback callback);
extern unsigned short WM_GetDispersionBeaconPeriod(void);
extern int WM_GetLinkLevel(void);
extern void *WM_GetSharedDataAddress(WmDataSharing *g, WmSharedSet *e, int bits);
extern int WM_PowerOff(WmCallback callback);
extern int WM_PowerOn(WmCallback callback);
extern void *WM_ReadMPData(volatile WmReceivedData *received, int aid);
extern int WM_SetWEPKeyEx(int callback, int mode, int keyId, int key);
extern int WM_StartDCF(int callback, void *buffer, unsigned int size);
extern int WM_StartDataSharing(WmDataSharing *sharing, unsigned int port, unsigned int aids,
    int stride, int isDouble);
extern int WM_StepDataSharing(WmDataSharing *sharing, void *ownData, WmSharedSet *set);
extern int WmCheckParentParameter(WmParentParameter *p);
extern void WmDataSharingReceiveCallback_Child(WmEvent *event);
extern void WmDataSharingReceiveCallback_Parent(WmEvent *event);
extern void *WmGetSharedDataAddress(WmDataSharing *grid, int mask, unsigned char *data, int bits);
extern void WmReceiveFifo(int tag, WmEvent *event, int flag);

#endif /* GAME_WM_OPERATIONS_H_ */
