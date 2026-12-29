#include "game/ov002_decision_cards.h"
#include "../game/card_rules.h"

int Card_GetCardNeededForSummon(int x) {
    switch (x) {
    case 0x164a: return BUTTERFLY_DAGGER_ELMA;
    case 0x164b: return SHOOTING_STAR_BOW_CEAL;
    case 0x164c: return GRAVITY_AXE_GRARL;
    case 0x164d: return WICKED_BREAKING_FLAMBERGE_BAOU;
    case 0x164e: return ROD_OF_SILENCE_KAY_EST;
    case 0x164f: return TWIN_SWORDS_OF_FLASHING_LIGHT_TRYCE;
    default:     return 0;
    }
}
