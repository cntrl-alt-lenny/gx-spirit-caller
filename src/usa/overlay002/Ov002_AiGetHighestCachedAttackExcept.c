#include "../game/ov002_prediction.h"

extern int Ov002_PassesAttackRestrictions(int player, int, int mode);

int Ov002_AiGetHighestCachedAttackExcept(int player, int exclude, int checkRestrictions) {
    char *base = (char *)&DUEL.players[player & 1];
    Ov002Slot *slots = (Ov002Slot *)(base + 0x30);
    Ov002WorkspaceAttack *row = (Ov002WorkspaceAttack *)AI_ROW(player);
    int slot;
    int highest = -1;

    for (slot = 0; slot <= 4; slot++) {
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
        if (row[slot].value > highest) {
            highest = row[slot].value;
        }
    }
    return highest;
}
