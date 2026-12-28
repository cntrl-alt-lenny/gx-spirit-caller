#include "../game/wireless_library.h"

extern unsigned char *gMbWork;
extern unsigned int gMbRequestedGameMask;
extern void *WM_ReadMPData(volatile WmReceivedData *received, int aid);
extern void Mb_HandleChildPacket(WmReceivedEntry *entry, unsigned int child);

void Mb_ProcessChildPackets(WmReceivedData *received) {
    unsigned short i;
    unsigned char *p;

    for (i = 0; i < 16; i++) {
        p = gMbWork + i * 0x5d4;
        if (p[0x1d52]) *(unsigned short *)(p + 0x1d4a) = 0;
    }
    gMbRequestedGameMask = 0;
    for (i = 1; i <= 15; i++) {
        WmReceivedEntry *entry = WM_ReadMPData(received, i);

        if (entry && entry->length != 0xffff && entry->length != 0) Mb_HandleChildPacket(entry, i);
    }
}
