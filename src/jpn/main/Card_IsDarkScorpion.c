#include "game/ov002_effect_cards.h"
#include "../game/card_tests.h"
#include "game/card_ids.h"

int Card_IsDarkScorpion(int id) {
    switch (id) {
    case 5183:
    case 5184:
    case DARK_SCORPION_BURGLARS:
    case CLIFF_THE_TRAP_REMOVER:
    case DARK_SCORPION_CHICK_THE_YELLOW:
    case DARK_SCORPION_GORG_THE_STRONG:
    case DARK_SCORPION_MEANAE_THE_THORN:
    case MUSTERING_OF_THE_DARK_SCORPIONS:
    case DARK_SCORPION_COMBINATION:
        return 1;
    default:
        return 0;
    }
}
