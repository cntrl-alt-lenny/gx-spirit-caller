#include "../game/ov002_chain.h"
#include "game/ov002_effect_cards.h"

extern char gOv002_Duel_SlotActive[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_HasSameName(int first, int second);
extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);

/* An own monster named Dark Magician that can be tributed and leaves a monster zone to use.
 * The first test makes the branches for an opposing slot unreachable. */
int Ov002_FitsDarkMagicianTribute(Ov002Effect *effect, int player, int slot) {
    if (effect->player != player) {
        return 0;
    }
    if (Card_HasSameName(Ov002_GetSlotCardId(player, slot), DARK_MAGICIAN) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }

    if (player != effect->player) {
        if (*(u16 *)(gOv002_Duel_SlotActive + (player & 1) * (int)sizeof(Ov002Player) +
                slot * (int)sizeof(Ov002Slot)) == 0) {
            return 0;
        }
    }

    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }

    return 1;
}
