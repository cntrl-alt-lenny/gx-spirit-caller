#include "../game/wireless_library.h"
#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

typedef struct {
    unsigned short command;
    unsigned short pad02;
    void *parent;
    unsigned char unk08[0x18];
    unsigned int unk20;
    unsigned short pad24;
    unsigned short unk26;
} StartConnectCommand;          /* 0x28 bytes */

extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

/* The parent descriptor length counts halfwords. Copy 24 bytes to unk08 or clear it if null. */
int WM_StartConnectEx(WmCallback callback, unsigned short *parent, void *unk08, unsigned int unk20,
    unsigned short unk26) {
    StartConnectCommand command;
    WmWork *work;
    int result;

    result = WMi_CheckStateEx(1, WM_STATE_IDLE);
    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (parent == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    DC_StoreRange(parent, *parent << 1);
    work = WMi_GetSystemWork();
    work->aid = 0;
    work->connectedAids = 0;
    WMi_SetCallbackTable(WM_COMMAND_START_CONNECT, (int)callback);
    command.command = WM_COMMAND_START_CONNECT;
    command.parent = parent;
    if (unk08 != 0) {
        MI_CpuCopyBytes(unk08, command.unk08, sizeof(command.unk08));
    } else {
        MI_CpuFill8(command.unk08, 0, sizeof(command.unk08));
    }
    command.unk20 = unk20;
    command.unk26 = unk26;
    result = WMi_SendCommandDirect(&command, sizeof(command));
    if (result == WM_ERRCODE_SUCCESS) {
        result = WM_ERRCODE_OPERATING;
    }
    return result;
}
