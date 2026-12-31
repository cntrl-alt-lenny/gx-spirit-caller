#include "../game/sound_playback.h"
#include "../game/sound_state.h"

extern void Sound_DoNothing(void);

/* When no music plays: loads the music that waits, or else resumes the one suspended last. */
void Sound_ResumeWaitingMusic(void) {
    SoundEntry *p;
    int i, count;
    SoundEntry *replace, *pending, *linked;

    for (;;) {
        linked = 0;
        pending = 0;
        replace = 0;
        count = 0;
        for (i = 0; i < SOUND_MUSIC_ENTRIES; i++) {
            p = gSound_MusicEntries[i];
            if (p) {
                if (p->state & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_SUSPENDED | SOUND_WAITING)) {
                    if (p->state & SOUND_WAITING) {
                        replace = p;
                    }
                    if (p->state & SOUND_SUSPENDED) {
                        if (!pending || p->rangeOrder > pending->rangeOrder) {
                            pending = p;
                        }
                    }
                } else {
                    if (!(p->state & SOUND_IS_LINK)) {
                        count++;
                    } else {
                        linked = p;
                    }
                }
            }
        }
        if (count > 0) {
            return;
        }
        if (replace) {
            SoundEntry *result;
            int slot = replace->channel;
            result = Sound_PreparePlaybackEntry(replace->id, slot | 0x8000, replace->fadeFrames,
                replace->options & ~0x6000);
            if (result) {
                if (replace != result) {
                    Sound_StopLinkedEntries(replace, 0);
                }
                if (!linked) {
                    gSound.currentMusic = slot;
                    gSound_MusicEntries[slot] = result;
                }
                Sound_UpdateCurrentMusicSlot();
                Sound_DoNothing();
                return;
            }
            if (Sound_IsOtherEntryActive(0)) {
                return;
            }
            Sound_StopLinkedEntries(replace, 0);
        } else {
            if (!pending) {
                return;
            }
            Sound_RequestPauseOrResume((int)pending, 0, pending->pauseFrames, pending->unk30[0],
                pending->resumeFrames);
            pending->state &= ~SOUND_SUSPENDED;
            Sound_UpdateCurrentMusicSlot();
            if (pending->linkedMusic >= 0) {
                SoundEntry *p = Sound_StartMusicWithOptionalLink(pending->linkedMusic, -1, 0x2601, 0,
                    pending->resumeFrames, 0xa0);
                if (p) {
                    pending->state |= SOUND_HAS_LINK;
                    p->state |= SOUND_IS_LINK;
                }
                pending->linkedMusic = -1;
            }
            Sound_DoNothing();
            return;
        }
    }
}
