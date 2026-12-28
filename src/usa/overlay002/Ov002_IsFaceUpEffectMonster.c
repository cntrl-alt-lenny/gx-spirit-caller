#include "../game/ov002_chain.h"

extern int Ov002_IsEffectMonsterInSlot(int player, int slot);

/* Slot filter: a face-up card in a monster zone that Ov002_IsEffectMonsterInSlot accepts. */
int Ov002_IsFaceUpEffectMonster(Ov002Effect *unusedEffect, int player, int slot) {
    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0)
        return 0;
    if (slot >= 5) return 0;
    {
        unsigned short faceUp =
            gOv002_Duel.players[player & 1].slots[slot].faceUp;
        if (faceUp == 0) return 0;
    }
    return (Ov002_IsEffectMonsterInSlot(player, slot) != 0) ? 1 : 0;
}
