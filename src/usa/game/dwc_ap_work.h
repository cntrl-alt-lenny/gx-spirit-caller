#ifndef GAME_DWC_AP_WORK_H_
#define GAME_DWC_AP_WORK_H_

extern void *DwcAp_GetWorkBlock(int sel);
extern void DwcAp_RecordError(int error);
extern int DwcAp_StartNetworkCheck(void);

#endif /* GAME_DWC_AP_WORK_H_ */
