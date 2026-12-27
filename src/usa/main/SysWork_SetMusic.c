#include "../game/system_calls.h"

void SysWork_SetMusic(u32 music) {
    SAVED_SYSTEM()->mapMusic = music;
}
