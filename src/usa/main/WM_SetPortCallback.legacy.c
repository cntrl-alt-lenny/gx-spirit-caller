/* WM_SetPortCallback: sets who gets the data of a port, or nobody. A new callback is called at once
 * with WM_STATECODE_PORT_INIT, to learn who is connected. */
#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/wm.h>
#include <nitro/wm_state.h>

extern void OS_GetMacAddress(unsigned char *out);
extern unsigned short WM_GetConnectedAIDs(void);

int WM_SetPortCallback(int port, WmCallback callback, int arg) {
    WmPortEvent event;
    int irq;
    int result;
    WmWork *work;

    if (callback != 0) {
        MI_CpuFill8(&event, 0, sizeof(event));
        event.command = WM_EVENT_PORT;
        event.error = WM_ERRCODE_SUCCESS;
        event.state = WM_STATECODE_PORT_INIT;
        event.port = port;
        event.buffer = 0;
        event.data = 0;
        event.length = 0;
        event.sequence = WM_NO_SEQUENCE;
        event.arg = arg;
        event.aid = 0;
        OS_GetMacAddress(event.mac);
    }
    irq = OS_DisableIrq();
    result = WMi_CheckInitialized();
    if (result != 0) {
        OS_RestoreIrq(irq);
        return result;
    }
    work = (WmWork *)WMi_GetSystemWork();
    work->portCallbacks[port] = callback;
    work->portArgs[port] = arg;
    if (callback != 0) {
        event.connectedAids = WM_GetConnectedAIDs();
        event.ownAid = WM_GetAID();
        callback((WmEvent *)&event);
    }
    OS_RestoreIrq(irq);
    return WM_ERRCODE_SUCCESS;
}
