#include "../game/download_play.h"

extern void *WM_ReadMPData(volatile WmReceivedData *received, int aid);

/* Clear the previous requests before collecting the highest requested block for each game. */
void Mb_ProcessChildPackets(WmReceivedData *received) {
    unsigned short i;
    MbWork *work;

    for (i = 0; i < MB_GAME_COUNT; i++) {
        /* With this shift, work->games[0] addresses MB_GAME(i) in gMbWork. */
        work = (MbWork *)((unsigned char *)gMbWork + i * (int)sizeof(MbGame));
        if (work->games[0].isActive) {
            work->games[0].wantedBlock = 0;
        }
    }
    gMbRequestedGameMask = 0;
    for (i = 1; i <= MB_CHILD_COUNT; i++) {
        WmReceivedEntry *entry = WM_ReadMPData(received, i);

        if (entry && entry->length != 0xffff && entry->length != 0) {
            Mb_HandleChildPacket(entry, i);
        }
    }
}
