#include "../game/sound.h"

/* Asks a sound to pause (mode SOUND_PAUSE) or to resume, with the fade lengths for both.
 * Returns 0 for a stopping sound, and for a resume of one that is not paused or pausing; a request
 * still waiting does not count. */
int Sound_SetEntryPause(SoundEntry *entry, int mode, int pauseFrames, int unk30, int resumeFrames) {
    unsigned short flags;

    entry->pauseFrames = pauseFrames;
    entry->unk30[0] = unk30;
    entry->resumeFrames = resumeFrames;

    flags = entry->flags & ~(SOUND_ENTRY_RESUME_REQUEST | SOUND_ENTRY_PAUSE_REQUEST);
    if (flags & SOUND_ENTRY_STOPPING) {
        return 0;
    }

    if (mode & SOUND_PAUSE) {
        flags |= SOUND_ENTRY_PAUSE_REQUEST;
    } else {
        if ((flags & (SOUND_ENTRY_PAUSED | 0x2 | SOUND_ENTRY_PAUSING |
                      SOUND_ENTRY_PAUSE_REQUEST)) == 0) {
            return 0;
        }
        flags |= SOUND_ENTRY_RESUME_REQUEST;
    }
    entry->flags = flags;
    return 1;
}
