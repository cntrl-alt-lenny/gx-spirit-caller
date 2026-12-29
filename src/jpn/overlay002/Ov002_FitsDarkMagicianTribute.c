#include "../game/ov002_chain.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

extern int Card_HasSameName(int first, int second);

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
        if (gOv002_Duel.players[player & 1].slots[slot].faceUp == 0) {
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
