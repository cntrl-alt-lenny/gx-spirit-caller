/* Either player can supply the removed card. */
#include "../game/ov002_duel.h"

int Ov002_CanActivateElementalHeroErikshieler(void) {
    return (gOv002_Duel.players[0].removedCount + gOv002_Duel.players[1].removedCount) != 0;
}
