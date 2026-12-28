#include <runtime/stdio.h>
#include "../game/datagrams.h"

typedef struct { int addr; } InAddr;

extern int gGsReportLocalIpCount;
extern InAddr gGsReport_Ipv4Addresses[];
extern char gGsReportLocalIpKeyFormat[], gGsReportLocalPortKey[], gGsReportNatNegKey[];
extern char gGsReportNatNegOnValue[], gGsReportNatNegOffText[], gGsReportStateChangedKey[];
extern char gGsReportGameNameKey[], gGsReportPublicIpKey[], gGsReportPublicPortKey[];
extern void *SOC_InetNtoA(InAddr address);

/* Tells the list server about this console. */
void GsReport_SendServerReport(GsReport *report, int reason) {
    GsReportBuffer buffer;
    char key[20];
    int i;

    buffer.len = 0;
    GsReport_InitPacketHeader(&buffer, 3, (unsigned char *)report->id);
    for (i = 0; i < gGsReportLocalIpCount; i++) {
        sprintf(key, gGsReportLocalIpKeyFormat, i);
        GsReport_AppendString(&buffer, key);
        GsReport_AppendString(&buffer, SOC_InetNtoA(gGsReport_Ipv4Addresses[i]));
    }
    GsReport_AppendString(&buffer, gGsReportLocalPortKey);
    GsReport_AppendInt(&buffer, report->port);
    GsReport_AppendString(&buffer, gGsReportNatNegKey);
    GsReport_AppendString(&buffer,
                          report->usesNat ? gGsReportNatNegOnValue : gGsReportNatNegOffText);
    if (reason != REPORT_PERIODIC) {
        GsReport_AppendString(&buffer, gGsReportStateChangedKey);
        GsReport_AppendInt(&buffer, reason);
    }
    GsReport_AppendString(&buffer, gGsReportGameNameKey);
    GsReport_AppendString(&buffer, report->gameName);
    if (report->addressFound != 0) {
        GsReport_AppendString(&buffer, gGsReportPublicIpKey);
        GsReport_AppendInt(&buffer, report->publicAddress);
        GsReport_AppendString(&buffer, gGsReportPublicPortKey);
        GsReport_AppendInt(&buffer, report->publicPort);
    }
    if (reason != REPORT_STOPPING) {
        GsReport_AppendFieldGroups(report, &buffer, 255, 0, 255, 0, 255, 0);
    } else {
        if (REPORT_BUFFER_SIZE - buffer.len >= 1) buffer.data[buffer.len++] = 0;
    }
    Gs_SendDatagram(report->socket, &buffer, buffer.len, 0, &report->server, 8);
    report->lastReportTime = Gs_GetMilliseconds();
    report->lastSendTime = report->lastReportTime;
    if (reason != REPORT_PERIODIC) report->isChangePending = 0;
}
