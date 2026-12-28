#include "../game/ov002_prediction.h"

extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);

/* The highest cached ATK among the player's monsters outside slot `exclude`, or -1 if none counts.
 * With checkRestrictions, only monsters that pass the attack restrictions count. */
int Ov002_AiGetHighestCachedAttackExcept(int player, int exclude, int checkRestrictions) {
    Ov002Slot *slots = DUEL.players[player & 1].slots;
    Ov002WorkspaceAttack *cache = (Ov002WorkspaceAttack *)AI_ROW(player);
    int slot;
    int highest = -1;

    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
        if (slot == exclude) {
            continue;
        }
        if (slots[slot].card.id == 0) {
            continue;
        }
        if (checkRestrictions != 0) {
            if (Ov002_PassesAttackRestrictions(player, slot, 1) == 0) {
                continue;
            }
        }
        if (cache[slot].value > highest) {
            highest = cache[slot].value;
        }
    }
    return highest;
}
