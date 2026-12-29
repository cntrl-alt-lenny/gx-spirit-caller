#ifndef GAME_OV004_WIFI_SCENE_H_
#define GAME_OV004_WIFI_SCENE_H_

/* Wi-Fi setup scenes and settings, including AOSS and WARPSTAR callbacks and shutdown. */

extern void *Ov004_AllocTestMemory(int unused, int size);
extern int Ov004_CloseWifiScene(void);
extern int Ov004_EndAossDriver(void);
extern void Ov004_FreeTestMemory(int unused, void *ptr, int size);
extern int Ov004_OpenWifiScene(void);
extern int Ov004_RunSettingsProgram(int heap, int language, int options);
extern int Ov004_StopWarpClient(void);
extern int Ov004_UpdateWifiScene(void);

#endif /* GAME_OV004_WIFI_SCENE_H_ */
