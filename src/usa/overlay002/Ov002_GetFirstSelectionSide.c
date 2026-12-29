#include "../game/ov002_turn.h"
#include "game/card_ids.h"
#include "../game/ov002_field_selection.h"

extern unsigned int Card_GetIcon(int id);

int Ov002_GetFirstSelectionSide(void) {
    if (Card_GetIcon(TURN.selectionCard) == 3) {
        switch (TURN.selectionCard) {
        case GERM_INFECTION:
        case PARALYZING_POTION:
        case MASK_OF_THE_ACCURSED:
        case EKIBYO_DRAKMORD:
        case FLINT:
            return 1 - TURN.selectionPlayer;
        default:
            return TURN.selectionPlayer;
        }
    }
    switch (TURN.selectionCard) {
    case COCOON_OF_EVOLUTION:
    case METALMORPH:
    case REINFORCEMENTS:
    case CASTLE_WALLS:
    case DARKNESS_APPROACHES:
    case RUSH_RECKLESSLY:
    case THE_RELIABLE_GUARDIAN:
    case RIRYOKU:
    case DE_FUSION:
    case COLLECTED_POWER:
    case DEAL_OF_PHANTOM:
    case 0x14b9:
    case READY_FOR_INTERCEPTING:
    case THE_SECRET_OF_THE_BANDIT:
    case BOOK_OF_TAIYOU:
    case BOOK_OF_MOON:
    case COMBINATION_ATTACK:
    case APPRENTICE_MAGICIAN:
    case KOITSU:
    case PITCH_BLACK_POWER_STONE:
    case 0x1690:
    case TSUKUYOMI:
    case WILD_NATURE_S_RELEASE:
    case 0x178e:
    case RARE_METALMORPH:
    case 0x190e:
    case RISING_ENERGY:
    case OJAMUSCLE:
    case HERO_RING:
    case 0x19f1:
    case COMMON_SOUL:
        return TURN.selectionPlayer;
    default:
        return 1 - TURN.selectionPlayer;
    }
}
