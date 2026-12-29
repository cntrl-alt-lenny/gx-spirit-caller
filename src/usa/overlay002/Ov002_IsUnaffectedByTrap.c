#include "../game/ov002_effect.h"

int Ov002_IsUnaffectedByTrap(int player, int slot, int opposingEffect) {
    return ((opposingEffect + 1) & Ov002_GetTrapImmunityMask(player, slot)) > 0;
}
