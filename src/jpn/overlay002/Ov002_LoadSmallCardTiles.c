#include "../game/ov002_board.h"

extern int Card_LoadSmallPicture(int id);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(int block);

int Ov002_LoadSmallCardTiles(void *unused, int tileSlot, int cardId) {
    char request[40];
    int handle = Card_LoadSmallPicture(cardId);
    int tileOffset;

    GraphicsLoad_Init(request);
    {
        unsigned short flags = *(unsigned short *)(request + 0x14);
        tileOffset = (tileSlot << 10) + SMALL_CARD_BACK;
        flags = (flags & ~0xf) | 9;
        *(unsigned short *)(request + 0x14) = flags;
    }
    *(int *)(request + 0) = handle;
    {
        unsigned short flags2 = *(unsigned short *)(request + 0x14);
        flags2 |= 0x10;
        *(int *)(request + 0xc) = tileOffset;
        *(unsigned short *)(request + 0x14) = flags2;
        *(unsigned short *)(request + 0x10) = (cardId != 0) ? -1 : 0;
    }
    GraphicsLoad_Run(request);
    Task_Invoke(handle);
    return tileOffset;
}
