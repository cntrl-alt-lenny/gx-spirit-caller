#include "../game/ov002_duel.h"

extern int Ov002_IsTrapMonster(int player, int slot);
extern int Ov002_FindFreeSpellZone(int player);
extern int Ov002_IsControlChangeBlocked(int player, int slot);

/* A face-down card may always change control. A trap monster also needs a free Spell/Trap zone
 * on the other side. Callers pass a card id; it is not used here. */
int Ov002_CanChangeControl(int player, int slot, int cardId) {
    if (gOv002_Duel.players[player & 1].slots[slot].card.id == 0) return 0;
    if (gOv002_Duel.players[player & 1].slots[slot].active == 0) return 1;
    if (Ov002_IsControlChangeBlocked(player, slot) != 0) return 0;
    if (Ov002_IsTrapMonster(player, slot) != 0) {
        if (Ov002_FindFreeSpellZone(1 - player) < 0) return 0;
    }
    return 1;
}
