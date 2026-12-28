#include "../game/sound.h"

/* Aims the cursors at a place in a request, where Sound_AddBlockReference adds the blocks. A negative
 * index starts at the beginning and empties the request's two lists. */
void Sound_SelectBlockSlot(SoundLoadRequest *request, int index, int soundId) {
    int start;
    int i;

    start = index;
    if (index < 0) {
        start = 0;
    }
    gSoundLoadState.soundId = soundId;
    gSoundCurrentBlockSlot[0] = start;
    gSoundLoadState.idCursor = &request->fileIds[start];
    gSoundLoadState.blockCursor = &request->blocks[start];
    if (index < 0) {
        for (i = 0; i < 8; i++) {
            request->blocks[i] = 0;
            request->fileIds[i] = 0xffff;
        }
    }
}
