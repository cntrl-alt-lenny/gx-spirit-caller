#include <nitro/os_irq.h>
#include <nnsys/fnd.h>
#include "../game/sound.h"

struct SndWaveArc;
extern void SND_SetWaveDataAddress(struct SndWaveArc *waveArc, int index, int address);

/* Drops the request's reference to its SoundBankWork. With the last one the work is freed, and so
 * is every wave it has listed so far that no other work refers to. */
void Sound_ReleaseArchiveRef(SoundLoadRequest *request) {
    SoundBankWork *work;
    SoundArcBlock **wave;
    int i;
    int count;
    int irq;
    char *waveArc;
    SoundArcBlock *block;

    if (gSoundLoadState.isDirect) {
        return;
    }
    if (!request->bankWork) {
        return;
    }
    request->bankWork->block.refs--;
    work = request->bankWork;
    if (work->block.refs) {
        return;
    }
    if (request->steps & SOUND_BANK_TABLE_MOVED) {
        wave = work->waves;
        count = work->waveCount;
        i = -1;
        irq = OS_DisableIrq();
        waveArc = (char *)Sound_FindArchiveBlock(work->waveArcFileId);
        if (!waveArc) {
            while (++i < count) {
                block = *wave;
                if (block && --block->refs == 0) {
                    if (block->slot) {
                        block->slot->owner = 0;
                        block->slot = 0;
                    }
                    NNS_FndRemoveListObject(&gSoundArchiveBlocks, block);
                    Sound_FreeArchiveBlock(block, 1);
                    *wave = 0;
                }
                wave++;
            }
        } else {
            while (++i < count) {
                block = *wave;
                if (block && --block->refs == 0) {
                    if (block->slot) {
                        block->slot->owner = 0;
                        block->slot = 0;
                    }
                    NNS_FndRemoveListObject(&gSoundArchiveBlocks, block);
                    Sound_FreeArchiveBlock(block, 1);
                    SND_SetWaveDataAddress(
                        (struct SndWaveArc *)(waveArc + SOUND_BLOCK_HEADER_SIZE), i, 0);
                    *wave = 0;
                }
                wave++;
            }
        }
        OS_RestoreIrq(irq);
    }
    NNS_FndRemoveListObject(&gSoundArchiveBlocks, request->bankWork);
    Sound_FreeArchiveBlock(&request->bankWork->block, 1);
    request->bankWork = 0;
}
