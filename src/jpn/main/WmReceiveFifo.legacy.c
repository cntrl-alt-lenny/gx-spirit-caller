/* WmReceiveFifo: an event of the wireless library has arrived. Passes it to the callback of its
 * command, of the indications or of its port, and tells every port when a console comes or goes. */
#include "../game/wm_operations.h"
#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm_state.h>

typedef unsigned short u16;

extern WmPortEvent gWmPortEvent;       /* the event for the ports */
extern unsigned char gWmPortEvent_Mac[];   /* its mac */
extern unsigned char gWmPortEvent_Ssid[];   /* its ssid */
extern void OS_HaltForever(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, int size);

void WmReceiveFifo(int tag, WmEvent *event, int flag) {
    void *mac;
    u16 second;
    WmWork *work = gWmSystemWork;
    u16 state, aid, ownAid, reason;
    void *ssid;
    u16 first, i;

    if (flag != 0) { /* bit 5 of the FIFO word */
        return;
    }
    DC_InvalidateRange(work->eventBuffer, WM_EVENT_BUFFER_SIZE);
    if (work->skipStatusInvalidate == 0) {
        DC_InvalidateRange(work->status, sizeof(WmStatus));
    }
    if (event != work->eventBuffer) {
        DC_InvalidateRange(event, WM_EVENT_BUFFER_SIZE);
    }
    if (event->head.command >= WM_COMMAND_COUNT) {
        if (event->head.command == WM_EVENT_INDICATION) {
            if (event->head.error == 0x13) {
                OS_HaltForever();
            }
            if (work->indicationCallback) {
                work->indicationCallback(event);
            }
        } else if (event->head.command == WM_EVENT_PORT) {
            if (work->portCallbacks[event->port.port]) {
                event->port.arg = work->portArgs[event->port.port];
                event->port.connectedAids = work->connectedAids;
                DC_InvalidateRange(event->port.buffer, work->status->receivedSize);
                work->portCallbacks[event->port.port](event);
            }
        } else if (event->head.command == WM_EVENT_DATA_SENT) {
            event->head.command = WM_COMMAND_SET_MP_DATA;
            if (event->sent.callback) {
                event->sent.callback(event);
            }
        }
    } else {
        /* WM_STATECODE_MPEND_IND or WM_STATECODE_MP_IND */
        if (event->head.command == WM_COMMAND_START_MP &&
            (u16)(event->packet.state + (u16)-WM_STATECODE_MPEND_IND) <= 1 &&
            event->head.error == WM_ERRCODE_SUCCESS) {
            DC_InvalidateRange(event->packet.received, work->status->receivedSize);
        }
        if (event->head.command == WM_COMMAND_END &&
            event->head.error == WM_ERRCODE_SUCCESS) {
            WmCallback callback = work->callbacks[event->head.command];

            WM_Finish();
            if (callback) {
                callback(event);
            }
            return;
        }
        if (work->callbacks[event->head.command]) {
            work->callbacks[event->head.command](event);
            if (gWmInitialized == 0) {
                return;
            }
        }
        if (event->head.command == WM_COMMAND_START_PARENT ||
            event->head.command == WM_COMMAND_START_CONNECT) {
            if (event->head.command == WM_COMMAND_START_PARENT) {
                mac = event->parent.mac;
                first = event->parent.unk2c;
                ssid = event->parent.ssid;
                state = event->parent.state;
                aid = event->parent.aid;
                reason = event->parent.unk12;
                first = event->parent.unk2c;
                second = event->parent.unk2e;
                ownAid = 0;
            } else if (event->head.command == WM_COMMAND_START_CONNECT) {
                first = event->connect.unk16;
                aid = 0;
                state = event->connect.state;
                mac = event->connect.mac;
                ownAid = event->connect.aid;
                reason = event->connect.unk0c;
                second = event->connect.unk18;
                ssid = 0;
            }
            if (state == WM_STATECODE_CONNECTED || state == WM_STATECODE_DISCONNECTED ||
                state == WM_STATECODE_DISCONNECTED_FROM_MYSELF) {
                if (state == WM_STATECODE_CONNECTED) {
                    work->connectedAids |= 1 << aid;
                } else {
                    work->connectedAids &= ~(1 << aid);
                }
                work->aid = ownAid;
                MI_CpuFill8(&gWmPortEvent, 0, sizeof(gWmPortEvent));
                gWmPortEvent.command = WM_EVENT_PORT;
                gWmPortEvent.state = state;
                gWmPortEvent.aid = aid;
                gWmPortEvent.ownAid = ownAid;
                gWmPortEvent.error = WM_ERRCODE_SUCCESS;
                gWmPortEvent.buffer = 0;
                gWmPortEvent.data = 0;
                gWmPortEvent.length = 0;
                gWmPortEvent.connectedAids = work->connectedAids;
                gWmPortEvent.sequence = WM_NO_SEQUENCE;
                gWmPortEvent.unk3c = reason;
                MI_CpuCopyBytes(mac, gWmPortEvent_Mac, 6);
                if (ssid) {
                    MIi_CpuCopy16(ssid, gWmPortEvent_Ssid, sizeof(gWmPortEvent.ssid));
                } else {
                    MIi_CpuClear16(0, gWmPortEvent_Ssid, sizeof(gWmPortEvent.ssid));
                }
                gWmPortEvent.unk40 = ownAid == 0 ? first : second;
                if (ownAid != 0) {
                    second = first;
                }
                gWmPortEvent.unk42 = second;
                for (i = 0; i < WM_PORT_COUNT; i++) {
                    gWmPortEvent.port = i;
                    if (work->portCallbacks[i]) {
                        gWmPortEvent.arg = work->portArgs[i];
                        work->portCallbacks[i]((WmEvent *)&gWmPortEvent);
                    }
                }
            }
        }
    }
    DC_InvalidateRange(work->eventBuffer, WM_EVENT_BUFFER_SIZE);
    WmClearFifoRecvFlag();
    if (event != work->eventBuffer) {
        event->head.command |= WM_COMMAND_BUFFER_FREE;
        DC_StoreRange(event, WM_EVENT_BUFFER_SIZE);
    }
}
