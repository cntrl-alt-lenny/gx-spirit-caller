#ifndef GAME_DWC_AP_SCAN_H_
#define GAME_DWC_AP_SCAN_H_

#include "../game/dwc_session.h"

/* Scan for access points and choose a network. */

extern int DwcAp_AdvanceSearch(DwcApWork *g, int state);
extern int DwcAp_BuildNetworkNameList(DwcApWork *work);
extern unsigned char DwcAp_BuildSavedAndFreeSpotList(DwcApWork *work);
extern int DwcAp_BuildScanList(int kind);
extern int DwcAp_CheckOtherSlotNamePrefix(void);
extern int DwcAp_FillOptionsForNetworkKind(DwcApWork *work, int kind, WepOptions *out);
extern unsigned char DwcAp_FindFirstUntried(void *data);
extern signed char DwcAp_GetNthSeenChannelIndex(int k);
extern int DwcAp_GetSelectedKind(void);
extern int DwcAp_GetSsidType(DwcApFound *rec, int n, DwcApCandidate *items);
extern void DwcAp_HandleFoundAccessPoint(DwcApFound *rec);
extern int DwcAp_IsUsbAccessPoint(unsigned char *ssid);
extern void DwcAp_MarkChannel(unsigned int n);
extern void DwcAp_MoveFoundApUp(int idx, DwcApWork *g);
extern unsigned char DwcAp_NextMatchingNetworkKind(DwcApWork *work);
extern unsigned int DwcAp_NormaliseNetworkKind(unsigned int x);
extern int DwcAp_PrepareFoundNetwork(DwcApWork *work);
extern int DwcAp_PrepareScanListOrRetry(DwcApWork *g);
extern int DwcAp_RecordAccessPoint(int kind, DwcApFound *rec, int flag, DwcApWork *g);
extern int DwcAp_RecordSelectedKind(DwcApWork *work);
extern int DwcAp_RunFoundApSearch(DwcApWork *work);
extern int DwcAp_SearchNextChannel(DwcApWork *work);
extern int DwcAp_SelectCandidate(DwcApWork *work, int state);
extern int DwcAp_StartFirstSearch(DwcApWork *work);
extern void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options);
extern void DwcAp_StartSearchForState(int state);
extern int DwcAp_StartSearchRound(DwcApWork *work);
extern int DwcAp_StepSearch(void);
extern void DwcAp_StoreNewCandidate(unsigned char kind, DwcApFound *rec, int flag, DwcApWork *g);
extern void DwcAp_StoreSelectedKind(unsigned int kind);
extern int DwcAp_TryConnect(DwcApWork *work);
extern void DwcAp_UpdateFoundAp(int idx, DwcApFound *rec, int flag, DwcApWork *g);
extern unsigned char DwcAp_UpdateReadyFlagsAndCountUnready(DwcApWork *g);
extern int DwcAp_UpdateSlotSearch(DwcApWork *work);

#endif /* GAME_DWC_AP_SCAN_H_ */
