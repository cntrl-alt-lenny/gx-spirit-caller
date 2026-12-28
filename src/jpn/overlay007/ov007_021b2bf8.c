#include "../game/ov007_core.h"

int Ov007_GetAttackSound(EffectView *view, int attack, int size) {
    return gOv007_Attacks[attack].sounds[size];
}
