/* Ov002_CanActivateWithFiveListableCards: helper(bit0, self->f0, 0); bool tail.
 *
 * Variant V5, size 0x2c. Bool-from-helper
 * recipe + arg variant.
 */

#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_list_actions.h"

int Ov002_CanActivateWithFiveListableCards(Ov002Effect *self, Ov002Effect *unused1) {
    return Ov002_CountListableCards(self->player, self->id, 0) >= 5;
}
