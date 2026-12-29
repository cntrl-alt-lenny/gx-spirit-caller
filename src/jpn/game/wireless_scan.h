#ifndef GAME_WIRELESS_SCAN_H_
#define GAME_WIRELESS_SCAN_H_

#include "../game/wireless_connect.h"
#include "../game/library_objects.h"
#include "../game/wm_records.h"
#include "game/wm_scan.h"

/* Manage wireless scans, access point lists and connection events. */

extern int WCM_BeginSearchAsync(void *a, void *b, unsigned int c);
extern void WCM_ClearApList(void);
extern int WCM_CompareBssID(const unsigned char *a, const unsigned char *b);
extern int WCM_EndSearchAsync(void);
extern int WCM_GetLinkLevel(void);
extern int WCM_TerminateAsync(void);
extern unsigned int WCM_UpdateOption(unsigned int flags);
extern void WCMi_CpsifRecvCallback(char *payload);
extern void WCMi_EntryApList(char *bssDesc, int scanValue);
extern int WCMi_GetRssiAverage(void);
extern void WCMi_ResetKeepAliveAlarm(void);
extern void WCMi_ShelterRssi(int sample);
extern ElementList WM_GetOtherElements(ScannedNetwork *input);
extern WcmApEntry *WcmAllocApList(void);
extern void WcmAppendApList(WcmApEntry *entry);
extern void WcmConfigure(const WcmConfig *config, void (*notify)(void *event));
extern int WcmCountBits(unsigned int bits);
extern void WcmEditScanExParam(char *bssid, unsigned char *ssid, unsigned int option);
extern int WcmGetLinkLevel(void);
extern unsigned short WcmGetNextScanChannel(int previous);
extern void WcmInitOption(void);
extern void WcmKeepAliveAlarm(void *unused);
/* `line` grows with the place of the call: a line number of the original file (guess). */
extern void WcmNotify(int result, int bssDesc, int detail, int line);
extern WcmApEntry *WcmSearchApList(unsigned char *addr);
extern WcmApEntry *WcmSearchIndexedApList(int key);
extern void WcmWcmbReset(WmEvent *event);
extern void WcmWmcbCommon(WmEvent *event);
extern void WcmWmcbConnect(WmEvent *event);
extern void WcmWmcbDisconnect(WmEvent *event);
extern void WcmWmcbEndDCF(WmEvent *event);
extern void WcmWmcbEndScan(WmEvent *self);
extern void WcmWmcbIndication(WmEvent *event);
extern void WcmWmcbScanEx(WmEvent *event);
extern void WcmWmcbStartDCF(WmEvent *event);
extern void *Wcm_GetAccessPointListHead(void);

#endif /* GAME_WIRELESS_SCAN_H_ */
