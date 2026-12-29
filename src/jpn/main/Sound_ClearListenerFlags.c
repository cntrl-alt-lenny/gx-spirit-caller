/* Sound_ClearListenerFlags: clear byte at global+0xef. */

#include "../game/sound_playback.h"

extern char gSound[];
void Sound_ClearListenerFlags(void) {
    gSound[0xef] = 0;
}
