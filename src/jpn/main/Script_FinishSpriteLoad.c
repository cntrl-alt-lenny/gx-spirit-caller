#include "../game/script_objects.h"

/* Called by the load queue when the load of a still sprite is done: picture, palette or both. */
void Script_FinishSpriteLoad(void *arg) {
    ScriptSprite *sprite = arg;

    sprite->loading = 0;
}
