#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_attack.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* Ov002_HasAttackOption  Has a legal attack. */

/* Whether to allow backing out when choosing a new attack target. */
int Ov002_CanDeclineAttackReplay(int player, int slot) {
    int opponent;

    if (Ov002_HasAttackOption(player, slot, 0) == 0) {
        return 1;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, AMAZONESS_ARCHERS) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STAUNCH_DEFENDER) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x1443) != 0) {
        return 0;
    }
    if (Ov002_IsCardActiveAt(player, slot, BERSERK_GORILLA) != 0) {
        return 0;
    }
    if (Ov002_IsCardActiveAt(player, slot, ULTIMATE_TYRANNO) != 0) {
        if (DUEL.players[player & 1].slots[slot].counter != 0) {
            return 0;
        }
    }
    if (Ov002_SlotHasEffectKind(player, slot, BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING, 4) != 0) {
        return 0;
    }

    opponent = 1 - player;
    if (Ov002_SlotHasEffect(opponent, PLAYER_EFFECTS, EARTHBOUND_SPIRITS_INVITATION) != 0) {
        return 0;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, TOON_DEFENSE) != 0) {
        return 0;
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, ASTRAL_BARRIER) != 0) {
        return 0;
    }
    if (Ov002_CountFaceUpMonstersLinkedToId(opponent, RING_OF_MAGNETISM) != 0) {
        if (Ov002_IsUnaffectedBySpell(player, slot, 1) == 0) {
            return 0;
        }
    }
    return 1;
}
