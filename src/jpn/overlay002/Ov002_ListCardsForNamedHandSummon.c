#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int func_ov002_021ca310(int, int);

void Ov002_ListCardsForNamedHandSummon(int player, int effectId, int filter) {
    int replacement;
    int id = DUEL.players[player & 1].hand[filter].id;

    switch (effectId) {
    case ANCIENT_LAMP:
        replacement = LA_JINN_THE_MYSTICAL_GENIE_OF_THE_LAMP;
        break;
    case 0x15d0:
        replacement = 0x15d1;
        break;
    case 0x15d4:
        replacement = 0x15d5;
        break;
    case CONTRACT_WITH_EXODIA:
        replacement = EXODIA_NECROSS;
        break;
    case 0x16fd:
        replacement = effectId;
        break;
    case RED_EYES_B_CHICK:
        replacement = RED_EYES_B_DRAGON;
        break;
    case 0x1821:
        replacement = 0x1820;
        break;
    case KAIBAMAN:
        replacement = BLUE_EYES_WHITE_DRAGON_0FA7;
        break;
    }
    if (Card_HasSameName(id, replacement) == 0) {
        return;
    }
    if (func_ov002_021ca310(player, replacement) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
