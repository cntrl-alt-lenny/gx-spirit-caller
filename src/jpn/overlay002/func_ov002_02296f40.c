#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);
extern int func_ov002_021fea18(Ov002Effect *self);

int func_ov002_02296f40(Ov002Effect *effect) {
    if (Card_GetType(effect->id) == CARD_TYPE_SPELL) {
        if (Ov002_CountActiveCardsOf(1 - effect->player, HORUS_THE_BLACK_FLAME_DRAGON_LV8, -1)) {
            return 1;
        }
        if (effect->category == 0) {
            if (Ov002_CountActiveCards(CURSE_OF_DARKNESS)) {
                return 1;
            }
        }
    } else if (Card_GetType(effect->id) == CARD_TYPE_TRAP) {
        if (Ov002_CountActiveCardsOf(1 - effect->player, 0x17c6, -1)) {
            return 1;
        }
        if (effect->category == 0) {
            if (Ov002_CountActiveCards(CHAIN_BURST)) {
                return 1;
            }
        }
    } else {
        if (Ov002_CountActiveCardsOf(effect->player, SKULL_DESCOVERY_KNIGHT, -1)) {
            return 1;
        }
    }
    return func_ov002_021fea18(effect);
}
