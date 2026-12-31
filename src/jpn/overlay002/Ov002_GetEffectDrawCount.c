#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"

int Ov002_GetEffectDrawCount(Ov002Effect *self) {
    int result = 0;
    switch (self->id) {
    case MASKED_SORCERER:
    case SKELENGEL:
    case AIRKNIGHT_PARSHATH:
    case CARD_OF_SAFE_RETURN:
    case JAR_OF_GREED:
    case 0x1533:
    case TOON_MASKED_SORCERER:
    case 0x15dc:
    case ROYAL_MAGICAL_LIBRARY:
    case 0x16bb:
    case 0x16c1:
    case HEART_OF_THE_UNDERDOG:
    case 0x16f7:
    case 0x16fb:
    case 0x1740:
    case 0x17d5:
    case 0x1911:
    case 0x191a:
    case 0x1a07:
    case GUARD_PENALTY:
    case 0x1a1f:
    case 0x1a22:
    case 0x1a90:
    case 0x1ae9:
    case 0x1b1a:
        result = 1;
        break;
    case 0x1175:
    case POT_OF_GREED:
    case APPROPRIATE:
    case PRECIOUS_CARDS_FROM_BEYOND:
    case CHAOS_GREED:
    case SUPERCHARGE:
    case ACCUMULATED_FORTUNE:
    case DESTINY_DRAW:
        result = 2;
        break;
    case 0x1748:
    case 0x1790:
        result = 3;
        break;
    case CARD_OF_SANCTITY:
        result = 2 - gOv002_Duel.players[self->player & 1].handCount;
        break;
    case 0x1501:
        result = 5 - gOv002_Duel.players[self->player & 1].handCount;
        break;
    case CORPSE_OF_YATA_GARASU:
        result = self->targets[2] == 1 ? 1 : 2;
        break;
    case 0x17d6:
        result = Ov002_SlotHasEffect(self->player, PLAYER_EFFECTS, self->id) + 1;
        break;
    case GOOD_GOBLIN_HOUSEKEEPING:
        result = Ov002_CountInGraveByExactId(self->player, self->id) + 1;
        break;
    case ELEMENTAL_HERO_BUBBLEMAN:
        if (gOv002_Duel.players[self->player & 1].handCount == 0) {
            Ov002CardWord *slot = &gOv002_Duel.players[self->player & 1].slots[self->slot].card;
            int count = Ov002_CountFieldCardsIncludingBattle(self->player);
            if (count == (self->copy == slot->index * 2 + slot->player)) {
                result = 2;
            }
        }
        break;
    case 0x1966:
        if (self->player != self->valueBit11) {
            if (self->player == self->eventPlayer) {
                result = 1;
            }
        }
        result++;
        break;
    case 0x19c7:
    case 0x1a63:
        result = 1;
        break;
    }
    return result;
}
