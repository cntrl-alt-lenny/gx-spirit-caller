#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "game/card_ids.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

/* No if bit 21 of the player-effect flags is set or one of these card effects forbids it. */
int Ov002_IsNormalSummonAllowed(int player) {
    if (((gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags >> 21) & 1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, SCAPEGOAT) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DARK_MAGIC_CURTAIN) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STRAY_LAMBS) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1973) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCardsOf(player, JAM_BREEDING_MACHINE, -1) != 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(THE_LAST_WARRIOR_FROM_ANOTHER_PLANET) != 0) {
        return 0;
    }
    if (Ov002_SlotHasCurrentTurnEffect(player, PLAYER_EFFECTS, NON_AGGRESSION_AREA) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, JUDGMENT_OF_PHARAOH, 1) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, LAVA_GOLEM) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1a92) != 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1436) != 0) {
        return 0;
    }
    return Ov002_CountActiveCardsOf(player, 0x1972, -1) == 0;
}
