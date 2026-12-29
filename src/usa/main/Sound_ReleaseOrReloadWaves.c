#include "../game/sound_load.h"
#include "../game/sound_mutexes.h"

#include <nitro/os_sync.h>
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>
#include "../game/sound.h"

/* For a paused sequence. With release, gives up its wave archive blocks and remembers which;
 * without, starts loading them again. Returns 1 on success (and in direct mode). */
int Sound_ReleaseOrReloadWaves(SoundLoadRequest *request, int flags, int release) {
    unsigned int id;
    SoundDef *def;
    int bankNo;
    SoundBankInfo *bankInfo;
    unsigned int i;
    SoundWaveArcInfo *waveArcInfo;
    unsigned int j;
    SoundArcBlock *block;
    unsigned int mask;

    if (!request) {
        return 0;
    }
    if (gSoundLoadState.isDirect) {
        return 1;
    }
    id = request->soundId;
    def = &gSoundDefs[(unsigned short)id];
    if (!NNS_SndArcGetSeqInfo(def->arcNo)) {
        return 0;
    }
    bankNo = def->bankNo;
    bankInfo = NNS_SndArcGetBankInfo(bankNo);
    if (!bankInfo) {
        return 0;
    }
    NNS_SndArcGetFileAddress(bankInfo->fileId);
    if (release) {
        gSoundLoaderMutexWanted = 1;
        OS_LockMutex(&gSoundLoaderMutex);
        Sound_ReleaseBankWorkReference(request);
        for (i = 0; i < 4; i++) {
            if (bankInfo->waveArcNo[i] == 0xffff) {
                continue;
            }
            waveArcInfo = NNS_SndArcGetWaveArcInfo(bankInfo->waveArcNo[i]);
            if (!waveArcInfo) {
                OS_UnlockMutex(&gSoundLoaderMutex);
                gSoundLoaderMutexWanted = 0;
                return 0;
            }
            for (j = 0;; j++) {
                if (request->fileIds[j] == 0xffff) {
                    break;
                }
                if (request->fileIds[j] == waveArcInfo->fileId) {
                    block = request->blocks[j];
                    if (block) {
                        request->droppedMask |= 1 << j;
                        request->blocks[j] = 0;
                        if (--block->refs == 0) {
                            Sound_ReleaseArchiveBlock(block);
                        }
                    }
                }
            }
        }
        OS_UnlockMutex(&gSoundLoaderMutex);
        gSoundLoaderMutexWanted = 0;
        return 1;
    } else {
        mask = request->droppedMask;
        for (i = 0; i < 8; i++, mask >>= 1) {
            if (mask & 1) {
                Sound_SelectBlockSlot(request, i, id);
                if (Sound_LoadBankWaveArchives(request, bankNo, flags)) {
                    request->droppedMask = 0;
                    return 1;
                }
                return 0;
            }
        }
        return 0;
    }
}
