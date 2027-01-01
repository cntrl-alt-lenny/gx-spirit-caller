#include "game/sound_load.h"
#include "game/sound_stream.h"
#include "game/sound_mutexes.h"

#include <nitro/os_thread.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>

#include "game/sound.h"

/* Four times, or once when `once` is not 0: fills one block of the most urgent stream from the
 * card while the reader is fewer than 7 blocks ahead of the playback; silence for a stopped or
 * ended stream. */
void Sound_FillStreamBuffers(int once) {
    SoundStreamPlayer *player;
    int rounds = 1;

    if (once == 0) {
        rounds = 4;
    }
    while (--rounds >= 0) {
        OS_LockMutex(&gSoundLoaderMutex);
        player = Sound_FindUrgentStream();
        if (player != 0) {
            SoundStreamCursor *cursors = player->cursors;   /* [0]: the reader, [1]: the playback */
            if (player->isReady == 0) {
                if (Sound_IsStreamHeaderLoaded(player) != 0) {
                    player->isReady = 1;
                }
            }
            if ((player->flags & SOUND_STREAM_IN_USE) &&
                !(player->flags & (SOUND_STREAM_NOT_STARTED | SOUND_STREAM_COPY_PENDING))) {
                int diff = cursors->blockCount - cursors[1].blockCount;
                if (diff < 7) {
                    if (diff < 0) {
                        player->flags |= SOUND_STREAM_COPY_PENDING;
                    } else {
                        /* the ring holds 8 blocks of 0x200 bytes for each channel */
                        unsigned int slot = (unsigned int)cursors->blockCount << 29;
                        if (player->flags & (SOUND_STREAM_STOPPED | SOUND_STREAM_NO_LOOP)) {
                            int i = 0;
                            int offset = 0;
                            do {
                                MIi_CpuClearFast(0, player->ringBuffer + offset + (slot >> 20),
                                    0x200);
                                i++;
                                offset += 0x1000;
                            } while (i < player->channelCount);
                        } else {
                            void *rows[2];
                            rows[0] = player->ringBuffer + (slot >> 20);
                            rows[1] = player->ringBuffer + 0x1000 + (slot >> 20);
                            Sound_FillStreamBuffer(player, rows, 0);
                        }
                    }
                }
            }
        }
        OS_UnlockMutex(&gSoundLoaderMutex);
    }
}
