/* Mb_HandleChildWirelessEvent: a child's callback of the wireless library. Starts the next command
 * and tells MbLink.eventCallback. */
#include "../game/download_play.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>

/* Keeps a parent that was found: in its old record, else in a new one while there is room. */
static inline void StoreParent(MbLink *link, WmScanEvent *event) {
    MbFoundParent *records = link->records;
    int i;

    for (i = 0; i < link->parentCount; i++) {
        if (event->mac[0] == records[i].event.mac[0]
            && event->mac[1] == records[i].event.mac[1]
            && event->mac[2] == records[i].event.mac[2]
            && event->mac[3] == records[i].event.mac[3]
            && event->mac[4] == records[i].event.mac[4]
            && event->mac[5] == records[i].event.mac[5]) {
            records[i].event.infoSize = event->infoSize;
            records[i].event.info = event->info;
            DC_InvalidateRange(&link->records[i], sizeof(link->scanBuffer));
            MI_DmaCopy16(gMbDmaChannel, link->scanBuffer, &link->records[i],
                sizeof(link->scanBuffer));
            link->lastFound = i;
            return;
        }
    }
    if (i < 16) {
        link->parentCount = i + 1;
        MIi_CpuCopy16(event, &records[i].event, sizeof(WmScanEvent));
        DC_InvalidateRange(&link->records[i], sizeof(link->scanBuffer));
        MI_DmaCopy16(gMbDmaChannel, link->scanBuffer, &link->records[i], sizeof(link->scanBuffer));
        link->lastFound = i;
    }
}

void Mb_HandleChildWirelessEvent(WmEvent *event) {
    MbLink *link = gMbCommWork;

    switch (event->head.command) {
    case WM_COMMAND_INITIALIZE:
        if (event->head.error != 0) {
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            return;
        }
        link->eventCallback(MB_EVENT_READY, event);
        Mb_ReportWirelessError(WM_COMMAND_SET_LIFE_TIME,
            WM_SetLifeTime((int)Mb_HandleChildWirelessEvent, gMbLifeTimeParam1, gMbLifeTimeParam2,
                data_0210260c, gMbWmLifeTimeLastArg));
        break;
    case WM_COMMAND_SET_LIFE_TIME:
        if (event->head.error != 0) {
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            return;
        }
        gMbScanParam.foundParent = link->scanBuffer;
        if (gMbScanParam.channel == 0) {
            gMbScanParam.channel = 1;
        }
        if (gMbScanParam.time == 0) {
            gMbScanParam.time = 200;
        }
        gMbScanParam.mac[0] = 0xff;
        gMbScanParam.mac[1] = 0xff;
        gMbScanParam.mac[2] = 0xff;
        gMbScanParam.mac[3] = 0xff;
        gMbScanParam.mac[4] = 0xff;
        gMbScanParam.mac[5] = 0xff;
        link->isScanning = 1;
        link->scansAllChannels = 1;
        Mb_ReportWirelessError(WM_COMMAND_START_SCAN,
            WM_StartScan((int)Mb_HandleChildWirelessEvent, &gMbScanParam));
        break;
    case WM_COMMAND_START_SCAN: {
        WmScanEvent *scan = &event->scan;

        if (scan->error != 0) {
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            return;
        }
        switch (scan->state) {
        case WM_STATECODE_SCAN_START:
            break;
        case WM_STATECODE_PARENT_FOUND:
            StoreParent(link, scan);
            link->eventCallback(MB_EVENT_PARENT_FOUND, event);
            if (link->isScanning == 0) {
                return;
            }
            if (link->scansAllChannels != 0 && Mb_SelectAllowedChannel(&gMbScanParam) == 0) {
                MBi_CommEnd();
            }
            Mb_ReportWirelessError(WM_COMMAND_START_SCAN,
                WM_StartScan((int)Mb_HandleChildWirelessEvent, &gMbScanParam));
            break;
        case WM_STATECODE_PARENT_NOT_FOUND:
            link->eventCallback(MB_EVENT_PARENT_NOT_FOUND, event);
            if (link->isScanning == 0) {
                return;
            }
            if (link->scansAllChannels != 0 && Mb_SelectAllowedChannel(&gMbScanParam) == 0) {
                MBi_CommEnd();
            }
            Mb_ReportWirelessError(WM_COMMAND_START_SCAN,
                WM_StartScan((int)Mb_HandleChildWirelessEvent, &gMbScanParam));
            break;
        default:
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            break;
        }
        break;
    }
    case WM_COMMAND_END_SCAN:
        if (event->head.error != 0) {
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            return;
        }
        Mb_ReportWirelessError(WM_COMMAND_START_CONNECT,
            WM_StartConnectEx((int)Mb_HandleChildWirelessEvent, link->parent, 0, 1, 0));
        break;
    case WM_COMMAND_START_CONNECT: {
        WmConnectEvent *connect = &event->connect;

        if (connect->error != 0) {
            link->parentCount = 0;
            link->eventCallback(MB_EVENT_CONNECT_FAILED, event);
            return;
        }
        switch (connect->state) {
        case WM_STATECODE_CONNECT_START:
            link->connectedAids = 0;
            link->packetsStarted = 1;
            break;
        case WM_STATECODE_CONNECTED:
            link->ownAid = connect->aid;
            link->eventCallback(MB_EVENT_CONNECTED, event);
            link->connectedAids = 1;
            if (WM_SetPortCallback(MB_PORT, Mb_HandleChildPortEvent, 0) != 0) {
                break;
            }
            Mb_ReportWirelessError(WM_COMMAND_START_MP,
                WM_StartMPEx(Mb_HandleChildWirelessEvent, link->receiveBuffer,
                    link->receiveBufferSize, link->sendBuffer, link->sendBufferSize,
                    link->unk52c == 0 ? 1 : 0, 0, 0, 0, 1, 1));
            break;
        case WM_STATECODE_DISCONNECTED:
            link->eventCallback(MB_EVENT_DISCONNECTED, event);
            link->connectedAids = 0;
            link->packetsStarted = 0;
            break;
        case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
            break;
        default:
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            break;
        }
        break;
    }
    case WM_COMMAND_START_MP:
        switch (event->packet.state) {
        case WM_STATECODE_MP_START:
            link->packetsStarted = 1;
            if (Mb_CanSendPacket() == 0) {
                return;
            }
            link->eventCallback(MB_EVENT_MAY_SEND, 0);
            break;
        case WM_STATECODE_MP_IND:
            break;
        case WM_STATECODE_MPACK_IND:
            break;
        default:
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            break;
        }
        break;
    case WM_COMMAND_SET_MP_DATA:
        link->isSending = 0;
        if (event->head.error == WM_ERRCODE_SUCCESS) {
            link->eventCallback(MB_EVENT_CHILD_SENT, event);
        } else if (event->head.error == WM_ERRCODE_TIMEOUT) {
            link->eventCallback(MB_EVENT_CHILD_SEND_TIMEOUT, event);
        } else {
            link->eventCallback(MB_EVENT_CHILD_SEND_FAILED, event);
        }
        link->eventCallback(MB_EVENT_MAY_SEND, 0);
        break;
    case WM_COMMAND_RESET:
        if (event->head.error != 0) {
            link->isEnding = 0;
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            return;
        }
        link->connectedAids = 0;
        gMbCommWork->packetsStarted = 0;
        Mb_ReportWirelessError(WM_COMMAND_END, WM_End(Mb_HandleChildWirelessEvent));
        break;
    case WM_COMMAND_END:
        if (event->head.error != 0) {
            link->isEnding = 0;
            link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            return;
        }
        link->isStarted = 0;
        gMbWork->isInitialized = 0;
        link->eventCallback(MB_EVENT_ENDED, event);
        break;
    case 21: /* a command whose meaning is not known */
        if (Mb_CanSendPacket() == 0) {
            return;
        }
        link->eventCallback(MB_EVENT_MAY_SEND, 0);
        break;
    case WM_EVENT_INDICATION:
        switch (event->head.state) {
        case WM_STATECODE_FIFO_ERROR:
            OS_HaltForever();
            break;
        case WM_STATECODE_INFORMATION:
            break;
        }
        break;
    default:
        link->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
        break;
    }
}
