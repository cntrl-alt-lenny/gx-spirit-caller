#include "../game/script_objects.h"

extern int Script_UpdateWindowPlanes(ScriptEffect *p);

/* Switches the window of the effect on, with no planes inside or outside it yet. */
int Script_EnableWindowEffect(ScriptEffect *effect) {
    effect->mode = SCRIPT_EFFECT_WINDOW;
    effect->visible = 1;
    Script_UpdateWindowPlanes(effect);
    effect->windowInside = 0;
    effect->windowOutside = 0;
    Script_SetWindowMasks(effect);
    return 1;
}
