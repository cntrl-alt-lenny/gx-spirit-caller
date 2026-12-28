#include "../game/script_objects.h"

extern int Script_UpdateWindowPlanes(ScriptEffect *p);

/* The opposite of Script_EnableWindowEffect. */
int Script_DisableWindowEffect(ScriptEffect *effect) {
    effect->mode = SCRIPT_EFFECT_NONE;
    effect->visible = 0;
    Script_UpdateWindowPlanes(effect);
    effect->windowInside = 0;
    effect->windowOutside = 0;
    Script_SetWindowMasks(effect);
    return 1;
}
