#include "game/ov002_decision_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);

int Ov002_IsBattleCardEffectEnabled(Ov002BattleCard *card) {
    if (Card_IsEffectMonster(card->id) != 0) {
        if (card->effectSuppression != 0) {
            return 0;
        }
        if (Ov002_CountActiveCards(SKILL_DRAIN) != 0) {
            return 0;
        }
        if (card->mode != 0) {
            if (Ov002_SlotHasEffect(0, PLAYER_EFFECTS, GORGON_S_EYE) != 0) {
                return 0;
            }
        }
        if (Card_GetFlipKind(card->id) == 1) {
            if (Ov002_CountActiveCards(ROYAL_COMMAND) != 0) {
                return 0;
            }
            if (Ov002_CountActiveCards(FIEND_SKULL_DRAGON) != 0) {
                return 0;
            }
        }
        if (Ov002_IsCardProhibited(card->id, card->packed) != 0) {
            return 0;
        }
    }
    return 1;
}
