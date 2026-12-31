#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_list_actions.h"

int Ov002_CanActivateBeckoningLight(Ov002Effect *self) {
    int result1 = Ov002_CountHandExceptSource(self, self->player);
    int result2 = Ov002_CountInGraveByAttribute(self->player, 1);
    if (result2 == 0) {
        return 0;
    }
    if (result1 != 0) {
        return result1 <= result2;
    }
    return 0;
}
