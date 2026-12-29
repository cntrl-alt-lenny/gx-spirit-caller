#ifndef GAME_DWC_AP_H_
#define GAME_DWC_AP_H_

#include "../game/dwc_ap_work.h"
#include "../game/dwc_session.h"

/* Set up a network connection and handle errors and shutdown. */

extern int DwcAp_AdvanceShutdown(unsigned char *p);
extern void *DwcAp_AllocateWorkBlock(int block, int size);
extern void DwcAp_ApplyDnsServers(DwcApWork *work);
extern void DwcAp_BuildSocketSettings(DwcApContext *context, DwcApWork *work,
    DwcApSocketSettings *out);
extern unsigned char DwcAp_CollectSavedNetworks(DwcApWork *work);
extern void DwcAp_CopyDigestSlice(const void *data, void *out);
extern void DwcAp_CopyTestSettings(int index, void *page);
extern int DwcAp_DecodeBase64(unsigned char *src, unsigned char *dst, unsigned int len,
    unsigned int cap);
extern int DwcAp_DecodeBase64Char(unsigned int c);
extern void DwcAp_DecodeKeyBytes(unsigned char *in, unsigned char *out);
extern void DwcAp_DecodeShapData(void *in, unsigned char *out);
extern void DwcAp_DeriveBytesFromName(void *ssid, void *key);
extern void DwcAp_DeriveShapKey(void *ssid, void *key);
extern int DwcAp_FindApType(DwcApFound *rec, DwcApWork *work);
extern void DwcAp_FreeWorkBlock(int block, void *p, int size);
extern void DwcAp_FreeWorkBlocks(void);
extern int DwcAp_GetCodeForErrorKind(int n);
extern int DwcAp_GetConnectErrorCode(DwcApContext *p);
extern int DwcAp_GetConnectFlags(DwcApWork *work);
extern int DwcAp_GetConnectionError(void);
extern int DwcAp_GetConnectionStatus(void);
extern int DwcAp_GetError4Code(void);
extern int DwcAp_GetError5Code(DwcApContext *context);
extern int DwcAp_GetErrorCode(void);
extern unsigned int DwcAp_GetState(void);
extern int DwcAp_GetUsbOrShapKind(DwcApFound *rec);
extern void DwcAp_HandleWcmNotify(void *event);
extern int DwcAp_HasShapMarker(unsigned char *ssid);
extern int DwcAp_InitConnection(DwcLinkSettings *settings);
extern unsigned DwcAp_MakeSubnetMask(int n);
extern int DwcAp_PollNetworkCheck(DwcApWork *work);
extern unsigned int DwcAp_ReadIpv4Address(const unsigned char *p);
extern void DwcAp_ReleaseSetupBlocks(void);
extern int DwcAp_SelectModeFlags(DwcApWork *work);
extern int DwcAp_StartSockets(DwcApWork *work);
extern int DwcAp_StartWireless(void);
extern int DwcAp_StepAssociation(void);
extern int DwcAp_StepConnection(void);
extern int DwcAp_StepErrorCleanup(void);
extern unsigned int DwcAp_StepNetworkSetup(void);
extern int DwcAp_StepRadioCleanup(void);
extern int DwcAp_StepShutdown(void);
extern int DwcAp_StepSocketCleanup(void);
extern int DwcAp_StepWirelessShutdown(void);
extern int DwcAp_TrySocketShutdown(void);
extern int DwcAp_WaitForHostAddress(DwcApWork *work);

#endif /* GAME_DWC_AP_H_ */
