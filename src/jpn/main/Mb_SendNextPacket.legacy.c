#include "../game/download_images.h"
#include <nitro/mi.h>

typedef unsigned short u16;
#include "../game/download_play.h"

extern int Mb_SendGameBlock(void);
extern int Mb_SendGameDescriptor(int);

int Mb_SendNextPacket(void) {
    u16 masks[5];
    u16 i;
    int result;

    MIi_CpuClear16(0, masks, sizeof(masks));
    for (i = 1; i <= MB_CHILD_COUNT; i++) {
        switch (gMbWork->childStates[i - 1]) {
        case MB_CHILD_CONNECTED:
            masks[0] |= 1 << i;
            break;
        case MB_CHILD_ACCEPTED:
            masks[1] |= 1 << i;
            break;
        case MB_CHILD_REFUSED:
            masks[2] |= 1 << i;
            break;
        case MB_CHILD_BOOTING:
            masks[3] |= 1 << i;
            break;
        case MB_CHILD_GAME_FULL:
            masks[4] |= 1 << i;
            break;
        }
    }
    if (masks[3]) {
        result = Mb_SendControlPacket(MB_COMMAND_BOOT, masks[3]);
    } else if (masks[0]) {
        result = Mb_SendControlPacket(MB_COMMAND_CONNECTED, masks[0]);
    } else if (masks[4]) {
        result = Mb_SendControlPacket(MB_COMMAND_GAME_FULL, masks[4]);
    } else if (masks[2]) {
        result = Mb_SendControlPacket(MB_COMMAND_REFUSED, masks[2]);
    } else if (masks[1]) {
        result = Mb_SendGameDescriptor(masks[1]);
    } else {
        result = Mb_SendGameBlock();
    }
    if (result == MB_NOTHING_TO_SEND) {
        result = Mb_SendControlPacket(MB_COMMAND_IDLE, 0xffff);
    }
    return result;
}
