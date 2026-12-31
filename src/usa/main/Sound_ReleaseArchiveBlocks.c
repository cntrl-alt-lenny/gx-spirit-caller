#include "../game/sound.h"

/* Drops one reference to a request; the last one frees it. Every call also drops one reference from
 * each block the request lists (fileIds up to 0xffff) and releases those that reach zero. */
void Sound_ReleaseArchiveBlocks(SoundLoadRequest *request) {
    unsigned int *id;
    SoundArcBlock **slot;
    int i;
    SoundArcBlock *block;

    if (!request) {
        return;
    }
    request->refCount--;
    if (request->refCount <= 0) {
        request->soundId = 0;
        request->state = 0;
    }
    Sound_ReleaseBankWorkReference(request);
    i = -1;
    slot = request->blocks;
    id = request->fileIds;
    for (;;) {
        if (*id == 0xffff) {
            return;
        }
        block = *slot;
        ++i;
        if (!block && !(request->droppedMask & (1 << i))) {
            block = Sound_FindArchiveBlock(*id);
        }
        if (block && --block->refs == 0) {
            Sound_ReleaseArchiveBlock(block);
            *slot = 0;
        }
        ++id;
        ++slot;
    }
}
