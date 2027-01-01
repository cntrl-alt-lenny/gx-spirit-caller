#include "game/wireless_data.h"
#include "game/wireless_library.h"

#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nitro/wm.h>

#define MAX_GAME_INFO_SIZE 0x70

/* Changes what the parent's beacon says about the game, while the parent runs. */
int WM_SetGameInfo(WmCallback callback, void *info, unsigned int size, int gameGroup,
    unsigned short groupId, unsigned char flags) {
    int result = WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_PARENT_MP);

    if (result != WM_ERRCODE_SUCCESS) {
        return result;
    }
    if (info == 0) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    if (size > MAX_GAME_INFO_SIZE) {
        return WM_ERRCODE_INVALID_PARAM;
    }
    MIi_CpuCopy16(info, gWmGameInfoBuffer, size);
    DC_StoreRange(gWmGameInfoBuffer, size);
    WMi_SetCallbackTable(WM_COMMAND_SET_GAME_INFO, (int)callback);
    result = WMi_SendCommand(WM_COMMAND_SET_GAME_INFO, 5, (int)gWmGameInfoBuffer, size, gameGroup,
        groupId, flags);
    return result == WM_ERRCODE_SUCCESS ? WM_ERRCODE_OPERATING : result;
}
