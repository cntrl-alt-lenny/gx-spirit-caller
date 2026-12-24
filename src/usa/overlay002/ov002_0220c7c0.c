/* Ov002_CanActivateElementalHeroErikshieler: returns 1 iff the two players' `removedCount` in
 * `data_ov002_022cf08c` add up to non-zero.
 *
 * mwcc folds the "add then test for non-zero" into `adds` (flag-setting
 * variant) and a predicated mov pair.
 */
#include "../game/ov002_duel.h"

int Ov002_CanActivateElementalHeroErikshieler(void) {
    return (data_ov002_022cf08c.players[0].removedCount + data_ov002_022cf08c.players[1].removedCount) != 0;
}
