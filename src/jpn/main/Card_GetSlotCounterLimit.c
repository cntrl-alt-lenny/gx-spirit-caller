#include "game/ov002_ai_cards.h"
#include "../game/card_rules.h"

int Card_GetSlotCounterLimit(int id) {
    switch (id) {
    case CASTLE_OF_DARK_ILLUSIONS:
    case PUMPKING_THE_KING_OF_GHOSTS:
    case 0x1810:
        return 0xffff;
    case SWORDS_OF_REVEALING_LIGHT:
    case BIG_EVOLUTION_PILL:
        return 3;
    case NIGHTMARE_S_STEELCAGE:
        return 2;
    case VISER_DES:
    case SEISMIC_SHOCKWAVE:
        return 3;
    case EKIBYO_DRAKMORD:
    case DIFFERENT_DIMENSION_CAPSULE:
    case DUST_BARRIER:
    case SWORDS_OF_CONCEALING_LIGHT:
    case FUTURE_FUSION:
        return 2;
    case CRUSH_CARD_VIRUS:
    case LIGHTFORCE_SWORD:
    case FINAL_COUNTDOWN:
    case DECK_DEVASTATION_VIRUS:
        return 0;
    case SEALED_GOLD_COFFER:
        return 0;
    case COCOON_OF_EVOLUTION:
    case GERM_INFECTION:
    case STIM_PACK:
    case 0x1529:
    case DARK_SNAKE_SYNDROME:
    case WAVE_MOTION_CANNON:
    case SHATTERED_AXE:
    case SPARK_BLASTER:
        return 0xffff;
    }
    return 0;
}

