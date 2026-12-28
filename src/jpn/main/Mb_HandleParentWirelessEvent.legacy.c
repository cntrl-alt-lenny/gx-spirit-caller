/* Mb_HandleParentWirelessEvent: the parent's callback of the wireless library. Starts the next
 * command and tells MbLink.eventCallback. */
#include "../game/download_play.h"
#include <nitro/os_time.h>

typedef unsigned int u32;

extern int gMbStartParentOption;       /* 1 from Mb_InitWork */

void Mb_HandleParentWirelessEvent(WmEvent *event) {
    switch (event->head.command) {
    case WM_COMMAND_INITIALIZE:
        if (event->head.error != 0) {
            gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
        } else {
            MBi_OnInitializeDone();
        }
        break;
    case WM_COMMAND_SET_LIFE_TIME:
        if (event->head.error != 0) {
            gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
        } else {
            Mb_ReportWirelessError(WM_COMMAND_SET_PARENT_PARAMETER,
                WM_SetParentParameter(Mb_HandleParentWirelessEvent, &gMbCommWork->parameter));
        }
        break;
    case WM_COMMAND_SET_PARENT_PARAMETER:
        gMbCommWork->eventCallback(MB_EVENT_READY, event);
        Mb_ReportWirelessError(WM_COMMAND_SET_BEACON_INDICATION,
            WM_SetBeaconIndication((int)Mb_HandleParentWirelessEvent, 1));
        break;
    case WM_COMMAND_SET_BEACON_INDICATION:
        if (event->head.error != 0) {
            gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
        } else {
            Mb_ReportWirelessError(WM_COMMAND_START_PARENT,
                WMi_StartParentEx(Mb_HandleParentWirelessEvent, gMbStartParentOption));
        }
        break;
    case WM_COMMAND_START_PARENT:
        if (event->head.error != 0) {
            gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            break;
        }
        switch (event->parent.state) {
        case WM_STATECODE_PARENT_START:
            gMbCommWork->connectedAids = 0;
            gMbCommWork->packetsStarted = 0;
            break;
        case WM_STATECODE_CONNECTED:
            if (gMbCommWork->isEnding == 1) {
                return;
            }
            gMbCommWork->connectedAids |= 1 << event->parent.aid;
            gMbCommWork->eventCallback(MB_EVENT_CHILD_JOINED, event);
            if (gMbCommWork->packetsStarted == 0 && gMbWork->isStartingPackets == 0) {
                gMbWork->isStartingPackets = 1;
                /* the plain comparison, without ? 1 : 0, does not match */
                Mb_ReportWirelessError(WM_COMMAND_START_MP,
                    WM_StartMPEx(Mb_HandleParentWirelessEvent, gMbCommWork->receiveBuffer,
                        gMbCommWork->receiveBufferSize, gMbCommWork->sendBuffer,
                        gMbCommWork->sendBufferSize, gMbCommWork->unk52c == 0 ? 1 : 0,
                        0, 0, 0, 1, 1));
            } else if (Mb_CanSendPacket() != 0) {
                gMbCommWork->eventCallback(MB_EVENT_MAY_SEND, 0);
            }
            break;
        case WM_STATECODE_DISCONNECTED:
            gMbCommWork->connectedAids &= ~(1 << event->parent.aid);
            gMbCommWork->eventCallback(MB_EVENT_CHILD_LEFT, event);
            break;
        case WM_STATECODE_BEACON_SENT:
            if (gMbCommWork->isEnding == 1) {
                return;
            }
            gMbCommWork->eventCallback(MB_EVENT_BEACON_SENT, event);
            break;
        case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
            return;
        default:
            gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            break;
        }
        break;
    case WM_COMMAND_START_MP:
        gMbWork->isStartingPackets = 0;
        switch (event->packet.state) {
        case WM_STATECODE_MP_START:
            gMbCommWork->packetsStarted = 1;
            gMbCommWork->eventCallback(MB_EVENT_MAY_SEND, 0);
            break;
        case WM_STATECODE_MPEND_IND:
            gMbCommWork->eventCallback(MB_EVENT_PARENT_RECEIVED, event->packet.received);
            break;
        default:
            gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            break;
        }
        break;
    case WM_COMMAND_SET_MP_DATA:
        if (gMbWork->unk74c8 != 0) {
            u32 used = 0;
            u32 i;

            for (i = 0; i < MB_CHILD_COUNT; i++) {
                if (gMbWork->childStates[i] != MB_CHILD_NONE) {
                    used++;
                    if (used >= 2) {
                        break;
                    }
                }
            }
            if (used == 1) {
                OS_SpinWait(13000);
            }
        }
        gMbCommWork->isSending = 0;
        if (event->head.error == WM_ERRCODE_SUCCESS) {
            gMbCommWork->eventCallback(MB_EVENT_PARENT_SENT, event);
            gMbCommWork->eventCallback(MB_EVENT_MAY_SEND, 0);
        } else if (event->head.error == WM_ERRCODE_SEND_QUEUE_FULL) {
            gMbCommWork->eventCallback(MB_EVENT_PARENT_QUEUE_FULL, event);
        } else {
            gMbCommWork->eventCallback(MB_EVENT_PARENT_SEND_FAILED, event);
            gMbCommWork->eventCallback(MB_EVENT_MAY_SEND, 0);
        }
        break;
    case WM_COMMAND_RESET:
        if (gMbWork->isLibraryKept == 0) {
            if (event->head.error != 0) {
                gMbCommWork->isEnding = 0;
                gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
            } else {
                gMbCommWork->connectedAids = 0;
                gMbCommWork->packetsStarted = 0;
                Mb_ReportWirelessError(WM_COMMAND_END, WM_End(Mb_HandleParentWirelessEvent));
            }
            break;
        }
        WM_SetPortCallback(MB_PORT, 0, 0);
        WM_SetIndCallback(0);
        /* fall through */
    case WM_COMMAND_END:
        if (event->head.error != 0) {
            gMbCommWork->isEnding = 0;
            gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
        } else {
            gMbCommWork->isStarted = 0;
            gMbWork->isInitialized = 0;
            gMbCommWork->eventCallback(MB_EVENT_ENDED, event);
        }
        break;
    case WM_COMMAND_DISCONNECT:
        if (event->head.error != 0) {
            return;
        }
        gMbCommWork->connectedAids &= ~event->disconnect.aids;
        break;
    case WM_EVENT_INDICATION:
        switch (event->head.state) {
        case WM_STATECODE_BEACON_RECV:
            gMbCommWork->eventCallback(MB_EVENT_BEACON_RECEIVED, event);
            break;
        case WM_STATECODE_DISASSOCIATE:
            gMbCommWork->eventCallback(MB_EVENT_DISASSOCIATE, event);
            break;
        case WM_STATECODE_REASSOCIATE:
            gMbCommWork->eventCallback(MB_EVENT_REASSOCIATE, event);
            break;
        case WM_STATECODE_AUTHENTICATE:
            gMbCommWork->eventCallback(MB_EVENT_AUTHENTICATE, event);
            break;
        case WM_STATECODE_FIFO_ERROR:
            OS_HaltForever();
            break;
        case WM_STATECODE_INFORMATION:
            break;
        }
        break;
    default:
        gMbCommWork->eventCallback(MB_EVENT_WIRELESS_ERROR, event);
        break;
    }
}
