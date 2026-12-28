/* WM_StartConnectEx: joins a parent or an access point that a scan has found. */
#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    unsigned short command;
    unsigned short pad02;
    void *parent;
    unsigned char ssid[0x18];
    unsigned int unk20;
    unsigned short pad24;
    unsigned short unk26;
} StartConnectCommand;          /* 0x28 bytes */

extern void func_02094688(void *src, void *dst, int size);

/* The first halfword of `parent` is its length in halfwords. `ssid` (guess) may be NULL. What the
 * last two do is not known. */
int WM_StartConnectEx(WmCallback callback, unsigned short *parent, void *ssid, unsigned int unk20,
    unsigned short unk26) {
    StartConnectCommand command;
    WmWork *work;
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != 0) {
        return result;
    }
    if (parent == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    DC_StoreRange(parent, *parent << 1);
    work = (WmWork *)WMi_GetSystemWork();
    work->aid = 0;
    work->connectedAids = 0;
    WMi_SetCallbackTable(WM_COMMAND_START_CONNECT, (int)callback);
    command.command = WM_COMMAND_START_CONNECT;
    command.parent = parent;
    if (ssid != 0) {
        func_02094688(ssid, command.ssid, sizeof(command.ssid));
    } else {
        MI_CpuFill8(command.ssid, 0, sizeof(command.ssid));
    }
    command.unk20 = unk20;
    command.unk26 = unk26;
    result = WMi_SendCommandDirect(&command, sizeof(command));
    if (result == 0) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
