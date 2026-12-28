#include "../game/ov007_core.h"

const char *Ov007_GetAttackName(EffectView *view, int attack) {
    return gOv007_Attacks[attack].name;
}
