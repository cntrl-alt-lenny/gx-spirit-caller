/* Mb_SendGameBlock: sends the next block of a game to the children that download it; the games take
 * turns. A block that is not in the cache is loaded first, for a later call. */
#include "../game/download_play.h"

typedef unsigned char u8;

int Mb_SendGameBlock(void) {
    MbBlock block;
    MbCommand command;
    u8 i;
    MbWork *work;
    int game;
    int start;
    MbCache *cache;
    void *data;
    MbTask *task;
    MbCacheBlock *lowest;
    MbCacheBlock *blocks;
    int j;

    if (gMbWork->gameCount == 0) {
        return MB_NOTHING_TO_SEND;
    }
    for (i = 0; i < MB_GAME_COUNT; i++) {
        work = gMbWork;
        work->currentGame = (work->currentGame + 1) % MB_GAME_COUNT;
        work = gMbWork;
        game = work->currentGame;
        if (work->games[game].isActive && work->games[game].downloadingAids) {
            break;
        }
    }
    if (i == MB_GAME_COUNT) {
        return MB_NOTHING_TO_SEND;
    }
    Mb_AdvanceBlockIndex(game);
    work = gMbWork;
    if (!Mb_GetBlockRange(&block, &work->games[work->currentGame].blockTable,
            work->games[work->currentGame].currentBlock,
            &work->games[work->currentGame].layout)) {
        return MB_NOTHING_TO_SEND;
    }
    work = gMbWork;
    command.type = MB_COMMAND_BLOCK;
    command.game = work->currentGame;
    command.block = work->games[work->currentGame].currentBlock;
    data = Mb_WriteParentCommand(&command, work->packet);
    start = block.offset -
        MB_GAME(gMbWork->currentGame).blockTable.offsets[(u8)block.segment] +
        MB_GAME(gMbWork->currentGame).segmentStarts[(u8)block.segment];
    cache = MB_GAME(gMbWork->currentGame).cache;
    if (!Mb_ReadCacheRange((char *)cache, start, data, block.size)) {
        task = &gMbWork->task;
        if (!Mb_IsTaskBusy((int *)task)) {
            if (cache->delay != 0) {
                cache->delay--;
            } else {
                blocks = cache->blocks;
                lowest = 0;
                /* the replaceable block that lies first in the archive */
                for (j = 0; j < MB_CACHE_BLOCK_COUNT; j++) {
                    if (blocks[j].state == MB_CACHE_REPLACEABLE) {
                        if (lowest == 0 || lowest->start > blocks[j].start) {
                            lowest = &blocks[j];
                        }
                    }
                }
                if (!lowest) {
                    OS_HaltForever();
                }
                cache->delay = 2;
                lowest->state = MB_CACHE_LOADING;
                lowest->start = start & ~0x1f;
                task->block = lowest;
                task->cache = cache;
                Mb_QueueTask(task, Mb_ReadGameBlock, 0, 4);
            }
        }
        return MB_NOTHING_TO_SEND;
    }
    work = gMbWork;
    return Mb_SendPacket(block.size + MB_PACKET_HEADER_SIZE,
        work->games[work->currentGame].downloadingAids, work->packet);
}
