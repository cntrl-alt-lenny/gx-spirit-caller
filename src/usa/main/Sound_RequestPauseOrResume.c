#include "../game/sound_playback.h"
#include "../game/sound.h"

/* Sound_SetEntryPause for the entry that Sound_FindEntry finds; when it finds none, for a group of
 * entries (SOUND_ALL_...). Negative fade lengths stand for 8 frames. A group returns 1 whatever its
 * entries say. */
int Sound_RequestPauseOrResume(int id, int mode, int pauseFrames, int unk30, int resumeFrames) {
    SoundEntry *entry;
    int i;

    if (!(gSound.flags & SOUND_SYSTEM_ENABLED)) {
        return 0;
    }
    if (pauseFrames < 0) {
        pauseFrames = 8;
    }
    if (unk30 < 0) {
        unk30 = 8;
    }
    if (resumeFrames < 0) {
        resumeFrames = 8;
    }
    entry = Sound_FindEntry(id);
    if (entry == 0) {
        entry = gSoundEntries;
        switch (id) {
        case SOUND_ALL_BUT_EFFECTS:
            for (i = 0; i < SOUND_ENTRY_COUNT; i++, entry++) {
                if (entry->number >= 0 && !(entry->id & SOUND_ID_EFFECT)) {
                    Sound_SetEntryPause(entry, mode, pauseFrames, unk30, resumeFrames);
                }
            }
            break;
        case SOUND_ALL_UNMARKED_EFFECTS:
            for (i = 0; i < SOUND_ENTRY_COUNT; i++, entry++) {
                if (entry->number >= 0 &&
                    (entry->id & (SOUND_ID_EFFECT | SOUND_ID_EFFECT_MARKED)) == SOUND_ID_EFFECT) {
                    Sound_SetEntryPause(entry, mode, pauseFrames, unk30, resumeFrames);
                }
            }
            break;
        case SOUND_ALL_MARKED_EFFECTS:
            for (i = 0; i < SOUND_ENTRY_COUNT; i++, entry++) {
                if (entry->number >= 0 &&
                    (entry->id & (SOUND_ID_EFFECT | SOUND_ID_EFFECT_MARKED)) ==
                        (SOUND_ID_EFFECT | SOUND_ID_EFFECT_MARKED)) {
                    Sound_SetEntryPause(entry, mode, pauseFrames, unk30, resumeFrames);
                }
            }
            break;
        case SOUND_ALL_EFFECTS:
            for (i = 0; i < SOUND_ENTRY_COUNT; i++, entry++) {
                if (entry->number >= 0 && (entry->id & SOUND_ID_EFFECT)) {
                    Sound_SetEntryPause(entry, mode, pauseFrames, unk30, resumeFrames);
                }
            }
            break;
        case SOUND_ALL:
            for (i = 0; i < SOUND_ENTRY_COUNT; i++, entry++) {
                if (entry->number >= 0) {
                    Sound_SetEntryPause(entry, mode, pauseFrames, unk30, resumeFrames);
                }
            }
            break;
        default:
            return 0;
        }
        return 1;
    }
    return Sound_SetEntryPause(entry, mode, pauseFrames, unk30, resumeFrames);
}
