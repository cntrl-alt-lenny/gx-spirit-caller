#include "../game/download_play.h"
#include <nitro/os_irq.h>

extern unsigned char gMbNextGameInfoId;     /* the next MbGameInfo.id */

/* Keep the program and image pointers for as long as the game is registered. */
int Mb_RegisterGame(const MbProgram *program, MbImage *image) {
    MbLayout *layout;
    unsigned char index = (unsigned char)MB_NO_GAME;
    int irq;
    unsigned char i;

    irq = OS_DisableIrq();
    if (!Mb_HasStarted()) {
        OS_RestoreIrq(irq);
        return 0;
    }
    if (gMbWork->gameCount + 1 > MB_GAME_COUNT) {
        OS_RestoreIrq(irq);
        return 0;
    }
    for (i = 0; i < MB_GAME_COUNT; i++) {
        if (gMbWork->games[i].program == program) {
            OS_RestoreIrq(irq);
            return 0;
        }
        if (gMbWork->games[i].isActive == 0) {
            index = i;
            break;
        }
    }
    if (i == MB_GAME_COUNT) {
        OS_RestoreIrq(irq);
        return 0;
    }
    gMbWork->games[index].program = program;
    layout = &gMbWork->games[index].layout;
    Mb_BuildGameLayout(layout, image);
    MI_CpuCopyBytes(program->unk1c, layout->unkc4, sizeof(layout->unkc4));
    if (!Mb_BuildBlockTable(&gMbWork->games[index].blockTable, layout)) {
        OS_RestoreIrq(irq);
        return 0;
    }
    Mb_BuildGameInfo((char *)&gMbWork->games[index].info, program, &gMbWork->owner);
    gMbWork->games[index].info.gameIndex = index;
    Mb_AppendGameInfo(&gMbWork->games[index].info);
    gMbWork->games[index].info.id = gMbNextGameInfoId++;
    gMbWork->games[index].joinedAids = 1;
    gMbWork->games[index].image = image;
    gMbWork->games[index].cache = &image->cache;
    gMbWork->games[index].segmentStarts = image->segmentStarts;
    /* the fourth block is only used when the program is not in memory as a whole */
    if (gMbWork->games[index].cache->blocks[MB_CACHE_BLOCK_COUNT - 1].state != MB_CACHE_FREE && !Mb_HasTaskWorker()) {
        Mb_ResetTask(&gMbWork->task);
        Mb_StartTaskWorker((MbWorker *)gMbWork->worker, sizeof(gMbWork->worker));
    }
    gMbWork->games[index].isActive = 1;
    gMbWork->gameCount++;
    OS_RestoreIrq(irq);
    return 1;
}
