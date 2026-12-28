#include "../game/script_objects.h"

/* Puts a visible sprite into the sprite list, unless it is a still one that hides while it loads, and
 * steps its palette fade if it has a buffer for that. */
int Script_DrawSprite(ScriptSprite *sprite) {
    if (sprite->active && sprite->visible) {
        if (sprite->isStill) {
            if (!sprite->hideWhileLoading || !sprite->loading) {
                Script_AddSprite(sprite);
            }
        } else {
            Script_AddAnimatedSprites(sprite);
        }
        if (sprite->paletteFading && sprite->paletteBuffer != 0) {
            Script_StepSpritePalette(sprite);
        }
    }
    return 1;
}
