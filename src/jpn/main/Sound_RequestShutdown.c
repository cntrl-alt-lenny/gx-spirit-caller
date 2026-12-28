#include "../game/sound_state.h"

extern int Sound_IsOtherEntryActive(SoundEntry *self);

/* Shuts down at once if asked to or if nothing plays, else after a fade. */
void Sound_RequestShutdown(int a) {
    if (!(gSound.flags & SOUND_STATE_RUNNING)) {
        return;
    }
    if (a != 0 || Sound_IsOtherEntryActive(0) == 0) {
        Sound_Shutdown();
        return;
    }
    Sound_FadeOut(SOUND_ALL, 0x10);
    gSound.flags |= SOUND_STATE_SHUTTING_DOWN;
}
