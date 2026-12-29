#include "../game/sound_load.h"
#include "../game/sound_state.h"

void Sound_SetThreadWakeup(int flag) {
    gSound.flags &= ~SOUND_STATE_UNK_8;
    if (flag != 0) {
        gSound.flags |= SOUND_STATE_UNK_8;
    }
}
