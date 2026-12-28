#include <runtime/stdio.h>
#include <runtime/string.h>

#include "../game/datagrams.h"

extern char gGsReportStaticObject[];
extern char gGsReportMasterHostFormat[];
extern int gGsReportLocalIpCount;
extern signed char gGsReportHostName[];
extern void Runtime_SetRandomSeed(unsigned int seed);
extern int rand(void);
extern void GsReport_CollectLocalAddresses(void);

/* Sets up the report in a new block stored in `out`, or in the static one when `out` is null.
 * Returns 0, or 3 when a public report's server cannot be resolved. */
int GsReport_InitReporting(GsReport **out, int socket, int port, const char *gameName,
                           const char *secretKey, int isPublic, int usesNat,
                           GsReportServerValueCallback writeServerValue,
                           GsReportIndexedValueCallback writePlayerValue,
                           GsReportIndexedValueCallback writeTeamValue,
                           GsReportKeysCallback listKeys, GsReportCountCallback getCount,
                           GsReportErrorCallback failed, void *user) {
    char hostName[64];
    int i;
    int hasFixedHost; /* gGsReportHostName holds a host to use instead of the game's own */
    int result;
    GsReport *report = (GsReport *)out;

    if (report == 0) {
        report = (GsReport *)gGsReportStaticObject;
    } else {
        *(GsReport **)report = GsMem_Alloc(sizeof(GsReport));
        report = *(GsReport **)report;
    }
    Runtime_SetRandomSeed(Gs_GetMilliseconds());
    strcpy(report->gameName, gameName);
    strcpy(report->secretKey, secretKey);
    report->port = port;
    report->lastReportTime = 0;
    report->lastSendTime = 0;
    report->socket = socket;
    report->retryCount = 1;
    report->user = user;
    report->writeServerValue = writeServerValue;
    report->writePlayerValue = writePlayerValue;
    report->writeTeamValue = writeTeamValue;
    report->listKeys = listKeys;
    report->getCount = getCount;
    report->failed = failed;
    report->natRequested = 0;
    report->received = 0;
    report->unkd4 = 0;
    report->isPublic = isPublic;
    report->ownsSocket = 0;
    report->usesNat = usesNat;
    report->publicAddress = 0;
    report->publicPort = 0;
    report->addressFound = 0;
    report->isChangePending = 0;
    for (i = 0; i < 4; i++) report->id[i] = rand() % 255;
    for (i = 0; i < 10; i++) report->recentIds[i] = -1;
    report->recentIndex = 0;
    if (gGsReportLocalIpCount == 0) GsReport_CollectLocalAddresses();
    if (isPublic != 0) {
        hasFixedHost = gGsReportHostName[0];
        if (hasFixedHost == 0) sprintf(hostName, gGsReportMasterHostFormat, gameName);
        result = GsReport_ResolveSockAddr(hasFixedHost ? (char *)gGsReportHostName : hostName, 0x6cfc,
                                          &report->server, 0);
    } else {
        result = 1;
    }
    return result ? 0 : 3;
}
