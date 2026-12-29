#include "../game/sound_playback.h"
#include "../game/sound_state.h"

int Sound_Init(char *name, char *base, int size, int priority, int arg) {
    return Sound_InitArchiveAndHeap(name, base, size, priority, arg);
}
