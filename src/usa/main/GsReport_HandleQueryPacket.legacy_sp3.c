#include "runtime/intrinsics.h"
#include <runtime/string.h>
#include "../game/datagrams.h"

/* A packet of the list server or of another console. Most are answered at once. A null `report` is
 * the default one. */
void GsReport_HandleQueryPacket(GsReport *report, signed char *data, int size, SocketAddress *from) {
    GsReportBuffer buffer;
    int i;
    signed char *id;
    signed char *payload;
    signed char tag;

    buffer.len = 0;
    if (report == 0) {
        report = gGsReportDefault;
    }
    if (data[0] == ';') {
        if (report->semicolonPacketCallback == 0) {
            return;
        }
        report->semicolonPacketCallback(data, size, from);
        return;
    }
    if (data[0] == '\\') {
        GsReport_BuildTextReply(report, &buffer);
        Gs_SendDatagram(report->socket, &buffer, buffer.len, 0, from, 8);
        return;
    }
    if (size < 7) {
        return;
    }
    if ((unsigned char)data[0] != 0xfe) {
        return;
    }
    if ((unsigned char)data[1] != 0xfd) {
        return;
    }
    if (report->retryCount > 0) {
        report->retryCount = 0;
    }
    id = data + 3;
    tag = data[2];
    payload = data + 7;
    size -= 7;
    GsReport_InitPacketHeader(&buffer, tag, (unsigned char *)id);
    switch (tag) {
    case 0:
        GsReport_AppendRequestedValues(report, &buffer, (unsigned char *)payload, size);
        break;
    case 1:
        if (size >= 13 && report->addressFound != 0) {
            GsReport_UpdateEndpointAndNotify(report, (char *)(payload + size - 13));
        }
        GsReport_AppendChallengeReply(report, &buffer, (char *)payload, size);
        break;
    case 2:
        if (size > 32) {
            size = 32;
        }
        buffer.data[0] = 5;
        memcpy(buffer.data + buffer.len, payload, size);
        buffer.len += size;
        break;
    case 4:
        /* An error number and a text. */
        if (report->retryCount == -1) {
            return;
        }
        for (i = 0; i < 4; i++) {
            if (id[i] != report->id[i]) {
                return;
            }
        }
        if (size < 2) {
            return;
        }
        report->retryCount = -1;
        report->failed(payload[0], (char *)payload + 1, report->user);
        return;
    case 6:
        /* A message with a number, which is sent back; a repeated one is dropped. */
        for (i = 0; i < 4; i++) {
            if (id[i] != report->id[i]) {
                return;
            }
        }
        if (size < 4) {
            return;
        }
        buffer.data[0] = 7;
        __memcpy(buffer.data + buffer.len, payload, 4);
        buffer.len += 4;
        __memcpy(&i, payload, 4);
        if (GsReport_CheckAndRecordId(report, i) == 0) {
            GsReport_DispatchClientMessage(report, (unsigned char *)payload + 4, size - 4);
        }
        break;
    case 8:
    default:
        return;
    }
    Gs_SendDatagram(report->socket, &buffer, buffer.len, 0, from, 8);
}
