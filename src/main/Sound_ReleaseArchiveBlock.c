#include <nitro/os_irq.h>
#include <nnsys/fnd.h>
#include <nnsys/snd_arc.h>
#include "game/sound.h"

/* Frees a block: lets go of its read slot, takes it off the list and, unless its number has one of
 * the three kinds that are no whole file, makes the library forget the file's address. */
void Sound_ReleaseArchiveBlock(SoundArcBlock *block) {
    if (block->slot != 0) {
        block->slot->owner = 0;
        block->slot = 0;
    }
    int kind;
    unsigned int id;
    int irq;
    irq = OS_DisableIrq();
    id = block->id;
    kind = SOUND_ID_KIND(id);
    NNS_FndRemoveListObject(&gSoundArchiveBlocks, block);
    Sound_FreeArchiveBlock(block, 1);
    if (!(kind == SOUND_KIND_VOW || kind == SOUND_KIND_ARCHIVE_WAVE ||
          kind == SOUND_KIND_BANK_WORK)) {
        NNS_SndArcSetFileAddress(id, 0);
    }
    OS_RestoreIrq(irq);
}
