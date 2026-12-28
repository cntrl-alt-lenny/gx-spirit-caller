#include "../game/script_objects.h"

int Script_ReleaseSprite(ScriptSprite *sprite) {
    if (sprite->state.pc == 0) {
        return 0;
    }
    if (sprite->isStill) {
        Script_UnloadSprite(sprite);
    } else {
        Script_UnloadAnimatedSprite(sprite);
    }
    sprite->state.pc = 0;
    return 1;
}
