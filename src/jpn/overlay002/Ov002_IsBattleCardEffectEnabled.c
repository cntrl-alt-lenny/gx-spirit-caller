#include "game/ov002_decision_cards.h"
#include "../game/ov002_battle.h"

enum { ROYAL_COMMAND = 0x148e };

extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsCardProhibited(int cardId, int copy);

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
