#include "../game/download_play.h"

/* Advance at the requested block or one or two ahead. Otherwise return to the request. */
void Mb_AdvanceBlockIndex(int game) {
    unsigned int wanted;
    unsigned int current;
    MbWork *work;

    if (!(gMbRequestedGameMask & (1 << game))) {
        return;
    }
    /* With this shift, work->games[0] addresses MB_GAME(game) in gMbWork. */
    work = (MbWork *)((unsigned char *)gMbWork + game * (int)sizeof(MbGame));
    if (!work->games[0].isActive) {
        return;
    }
    if (!work->games[0].downloadingAids) {
        return;
    }
    current = work->games[0].currentBlock;
    wanted = work->games[0].wantedBlock;
    if (wanted <= current) {
        if ((int)current <= (int)(wanted + 2)) {
            work->games[0].currentBlock = current + 1;
            return;
        }
    }
    work->games[0].currentBlock = wanted;
}

