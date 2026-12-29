#ifndef GAME_DWC_BACKUP_H_
#define GAME_DWC_BACKUP_H_

#include "../game/dwc_session.h"
#include "game/types.h"

/* Read and update saved wireless settings and console identifiers. */

extern int DWC_Auth_CheckWiFiIDNeedCreate(void);
extern int DWC_BACKUPlCheckSsid(const unsigned char *buf);
extern int DWC_BM_CheckApRecord(DwcSettingsPage *page);
extern int DWC_BM_Init(DwcSettingsWork *work);
extern int DWCi_AUTH_GetNewWiFiInfo(DwcConsoleId *id);
extern int DWCi_AUTH_MakeWiFiID(void *arg);
extern void DWCi_BACKUPlConvMaskAddr(int shift, unsigned char *out);
extern int DWCi_BACKUPlConvMaskCidr(unsigned char *p);
extern u8 *DWCi_BACKUPlConvWifiInfo(DwcConsoleId *id);
extern char *DWCi_BACKUPlGetWifi(void);
extern int DWCi_BACKUPlInit(unsigned short *p);
extern int DWCi_BACKUPlRead(void *arg);
extern void DWCi_BACKUPlSetWiFi(const unsigned char *owner);
extern int DWCi_BACKUPlWriteAll(DwcSettingsWork *work);
extern int DWCi_BACKUPlWritePage(char *dst, int *flags, void *arg);
extern int DWCi_BM_GetApInfo(void *arg);
extern void initPage(DwcSettingsPage *pages, int index);

#endif /* GAME_DWC_BACKUP_H_ */
