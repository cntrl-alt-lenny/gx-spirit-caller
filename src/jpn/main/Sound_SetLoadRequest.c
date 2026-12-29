#include "../game/sound_load.h"
#include "../game/sound.h"

/* Notes the sound in a request: marked ready if the file list is empty or SOUND_LOAD_NOW is set. */
void Sound_SetLoadRequest(SoundLoadRequest *request, int soundId, int flags) {
    if (request == 0) {
        return;
    }

    request->unk0 = 0;
    request->state = SOUND_REQUEST_READING;
    if (request->fileIds[0] == 0xffff || (flags & SOUND_LOAD_NOW)) {
        request->state = SOUND_REQUEST_READY;
    }
    request->soundId = soundId;
    request->loadFlags = flags;
}
