#include "game/sound_load.h"
#include "game/sound_mutexes.h"

#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nnsys/fnd.h>
#include "game/sound.h"

/* The stream thread: takes the queued nodes one by one and gives them back to the free list. For
 * a player in use it first fills the node's buffers, with silence before the start and after the
 * end; silence does not move the play position. */
void Sound_RunStreamThread(void) {
    int irq;
    int i;
    SoundStreamCursor *cursors;
    SoundStreamPlayer *player;
    unsigned int size;
    SoundStreamNode *node;

    for (;;) {
        OS_SleepThread(0);
        for (;;) {
            OS_LockMutex(&gSoundStreamMutex);
            irq = OS_DisableIrq();
            node = (SoundStreamNode *)NNS_FndGetNextListObject(&gSoundStreamPendingRequests, 0);
            if (node) {
                node->player->queuedCount--;
                NNS_FndRemoveListObject(&gSoundStreamPendingRequests, node);
            }
            OS_RestoreIrq(irq);
            if (!node) {
                OS_UnlockMutex(&gSoundStreamMutex);
                break;
            }
            player = node->player;
            if (player->flags & SOUND_STREAM_IN_USE) {
                /* cursors[0] counts the blocks read ahead into the ring, cursors[1] those
                 * played. The ring holds 8 blocks of 0x200 bytes for each channel, the
                 * channels 0x1000 apart. */
                cursors = player->cursors;
                if (player->flags & SOUND_STREAM_END_REACHED) {
                    player->endCountdown--;
                    if (player->endCountdown <= 0) {
                        player->flags |= SOUND_STREAM_ENDED | SOUND_STREAM_STOPPED;
                    }
                }
                if (!(player->flags & SOUND_STREAM_PREPARED)) {
                    if (cursors[1].blockCount >= 3) {
                        player->flags |= SOUND_STREAM_PREPARED;
                    }
                }
                if (player->cursors->blockCount >= 8 && cursors[1].blockCount >= 8) {
                    player->cursors->blockCount &= 7;
                    cursors[1].blockCount &= 7;
                }
                size = node->size;
                if (!(player->flags & SOUND_STREAM_PREPARED) ||
                    (player->flags & (SOUND_STREAM_END_REACHED | SOUND_STREAM_STOPPED))) {
                    i = 0;
                    do {
                        MIi_CpuClearFast(0, node->dest[i], size);
                        i++;
                    } while (i < player->header->channelCount);
                    if (!(player->flags & SOUND_STREAM_PREPARED)) {
                        cursors[1].blockCount++;
                    }
                } else {
                    if (player->cursors->blockCount - cursors[1].blockCount <= 0) {
                        Sound_ResetStreamBlockFill(&cursors[1]);
                        cursors[1].pos0 = cursors[1].pos1 = cursors[1].pos;
                        Sound_FillStreamBuffer(player, &node->dest[0], 1);
                    } else {
                        int offset;
                        unsigned int slot;
                        int channel;

                        channel = 0;
                        /* slot >> 20 is (blockCount & 7) * 0x200 */
                        slot = (unsigned int)cursors[1].blockCount << 29;
                        offset = 0;
                        do {
                            MIi_CpuCopyFast((int *)(player->ringBuffer + offset + (slot >> 20)),
                                            node->dest[channel], size);
                            offset += 0x1000;
                            channel++;
                        } while (channel < player->channelCount);
                        {
                            unsigned int pos = cursors[1].pos + player->blockStep;
                            unsigned int end = player->end;

                            if (pos >= end) {
                                pos = player->header->loopStart + (pos - end);
                                if (player->flags & SOUND_STREAM_NO_LOOP) {
                                    pos = end;
                                }
                            }
                            cursors[1].pos = pos;
                        }
                        cursors[1].blockCount++;
                    }
                    if (cursors[1].pos >= player->end) {
                        player->flags |= SOUND_STREAM_END_REACHED;
                        player->endCountdown = 4;
                    }
                }
            }
            irq = OS_DisableIrq();
            NNS_FndAppendListObject(&gSoundFreeStreamRequests, node);
            OS_RestoreIrq(irq);
            OS_UnlockMutex(&gSoundStreamMutex);
        }
    }
}
