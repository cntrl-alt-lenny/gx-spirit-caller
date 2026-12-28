#include "game/ov002_ai_cards.h"
#include "../game/ov002_field.h"

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountMonsters(int player);
extern int Ov002_HasNoAttacksLeft(int player, int slot);
extern int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);

/* Whether a face-up monster can attack now. Two monsters can do so in Defense Position, but not
 * while slot flag 6 switches off their effect. The mode only goes on to the restrictions. */
int Ov002_CanAttack(int player, int slot, int mode) {
    int id = Ov002_GetSlotCardId(player, slot);

    if (id == 0) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].battlePosition != 0) {
        switch (id) {
        case 0x12b4:
            if ((DUEL.players[player & 1].slots[slot].flags >> 6) & 1) {
                return 0;
            }
            break;
        case ELEMENTAL_HERO_RAMPART_BLASTER:
            if ((DUEL.players[player & 1].slots[slot].flags >> 6) & 1) {
                return 0;
            }
            if (Ov002_CountMonsters(1 - player) != 0) {
                return 0;
            }
            break;
        default:
            return 0;
        }
    }
    if (Ov002_HasNoAttacksLeft(player, slot) != 0) {
        return 0;
    }
    return Ov002_PassesAttackRestrictions(player, slot, mode);
}
