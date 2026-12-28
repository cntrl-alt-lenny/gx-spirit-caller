#include <nnsys/fnd_heap.h>
#include <nnsys/snd_arc.h>
#include "../game/sound.h"

extern int Heap_GetBlockSize(void *p);
extern void SND_DestroyBank(void *bank);
extern void SND_DestroyWaveArc(void *waveArc);

/* Gives a block back to the sound heap. With unregister, the library first lets go of a bank or a
 * wave archive whose file it still has the address of. */
void Sound_FreeArchiveBlock(SoundArcBlock *block, int unregister) {
    Heap_GetBlockSize(block);
    if (unregister != 0) {
        switch (block->type) {
        case SOUND_BLOCK_TYPE_SEQ:
            break;
        case SOUND_BLOCK_TYPE_BANK:
            if (NNS_SndArcGetFileAddress(block->id) != 0) {
                SND_DestroyBank(SOUND_BLOCK_DATA(block));
            }
            break;
        /* All cases listed: the original jumps through a table of 8. */
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        case SOUND_BLOCK_TYPE_WAVEARC:
        case SOUND_BLOCK_TYPE_WAVEARC_HEAD:
            if (NNS_SndArcGetFileAddress(block->id) != 0) {
                SND_DestroyWaveArc(SOUND_BLOCK_DATA(block));
            }
            break;
        }
    }
    NNS_FndFreeToExpHeap(data_0219b250, block);
}
