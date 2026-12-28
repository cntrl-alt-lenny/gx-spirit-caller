#include "../game/dwc_match.h"
#include "../game/datagrams.h"

extern int Gt2_GetSocketHandle(void *socket);
extern unsigned short Gt2_GetLocalPort(void *socket);
extern int DwcMatch_CheckReportingResult(int result);
extern void DwcMatch_HandleServerCommands(unsigned char *data, int size, void *user);
extern void DwcMatch_HandleNatId(unsigned int cookie, void *user);
extern void DwcMatch_SetPublicAddress(unsigned int address, unsigned short port, void *user);
extern void DwcMatch_OnReportError(int error, char *message, void *user);
extern int DwcMatch_CountReportEntries(int kind, void *user);
extern void DwcMatch_ListReportKeys(int kind, GsReportKeyList *keys, void *user);
extern void DwcMatch_SkipGroup2KeyReport(int key, int index, GsReportBuffer *report, void *user);
extern void DwcMatch_SkipPlayerValueReport(int key, int index, GsReportBuffer *report, void *user);
extern void DwcMatch_WriteReportValue(int key, GsReportBuffer *report, void *user);

/* Starts reporting this console to the server list under `profileId`; it stands there only some
 * time later. Returns 0 on success, and also if it reports already: then `profileId` is unused. */
int DwcMatch_InitServerReporting(int profileId) {
    int i;
    int result;

    if (DWC_MATCH->report != 0) {
        return 0;
    }
    DWC_MATCH->ownProfileId = profileId;
    for (i = 0; i < 5; i++) {
        DwcMatchWork *work = DWC_MATCH;
        int socketHandle = Gt2_GetSocketHandle(*DWC_MATCH->socket);
        int port = Gt2_GetLocalPort(*DWC_MATCH->socket);
        DwcMatchWork *nameWork = DWC_MATCH;

        result = GsReport_InitReporting(&work->report, socketHandle, port,
                                        nameWork->gameName, DWC_MATCH->secretKey, 1, 1,
                                        DwcMatch_WriteReportValue, DwcMatch_SkipPlayerValueReport,
                                        DwcMatch_SkipGroup2KeyReport, DwcMatch_ListReportKeys,
                                        DwcMatch_CountReportEntries, DwcMatch_OnReportError, 0);
        if (result == 0) break;
        if (result != 3 || i == 4) {
            DwcMatch_CheckReportingResult(result);
            return result;
        }
    }
    DWC_MATCH->publicAddress = 0;
    DWC_MATCH->publicPort = 0;
    GsReport_SetAddressCallback(DWC_MATCH->report, DwcMatch_SetPublicAddress);
    GsReport_SetNatCookieCallback(DWC_MATCH->report, DwcMatch_HandleNatId);
    GsReport_SetClientMessageCallback(DWC_MATCH->report, DwcMatch_HandleServerCommands);
    GsReport_ReportStateChange(DWC_MATCH->report);
    return result;
}
