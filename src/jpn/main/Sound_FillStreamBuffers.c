#include "../game/sound_load.h"
#include "../game/sound_stream.h"
#include "../game/sound_mutexes.h"

#include <nitro/os_thread.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>

#include "../game/sound.h"

void Sound_FillStreamBuffers(int arg) {
    SoundStreamPlayer *p;
    int n = 1;
    if (arg == 0) {
        n = 4;
    }
    while (--n >= 0) {
        OS_LockMutex(&gSoundLoaderMutex);
        p = Sound_FindUrgentStream();
        if (p != 0) {
            SoundStreamCursor *info = p->cursors;
            if (p->isReady == 0) {
                if (Sound_IsStreamHeaderLoaded(p) != 0) {
                    p->isReady = 1;
                }
            }
            if ((p->flags & 0x8000) && !(p->flags & 0x2010)) {
                int diff = info->blockCount - info[1].blockCount;
                if (diff < 7) {
                    if (diff < 0) {
                        p->flags |= 0x10;
                    } else {
                        unsigned int slot = (unsigned int)info->blockCount << 29;
                        if (p->flags & 3) {
                            int i = 0;
                            int offset = 0;
                            do {
                                MIi_CpuClearFast(0, p->ringBuffer + offset + (slot >> 20), 0x200);
                                i++;
                                offset += 0x1000;
                            } while (i < p->channelCount);
                        } else {
                            void *rows[2];
                            rows[0] = p->ringBuffer + (slot >> 20);
                            rows[1] = p->ringBuffer + 0x1000 + (slot >> 20);
                            Sound_FillStreamBuffer(p, rows, 0);
                        }
                    }
                }
            }
        }
        OS_UnlockMutex((OSMutex *)&gSoundLoaderMutex);
    }
}
