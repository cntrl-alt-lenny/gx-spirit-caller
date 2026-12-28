/* Ov002_CanActivateElementalHeroErikshieler: returns 1 iff the two players' `removedCount` in
 * `gOv002_Duel` add up to non-zero.
 *
 * mwcc folds the "add then test for non-zero" into `adds` (flag-setting
 * variant) and a predicated mov pair.
 */
#include "../game/ov002_duel.h"

int Ov002_CanActivateElementalHeroErikshieler(void) {
    return (gOv002_Duel.players[0].removedCount + gOv002_Duel.players[1].removedCount) != 0;
}
