#include "../game/ov002_effect_steps.h"

extern int Card_IsToken(int id);

int Ov002_FitsSlotAffectedToken(Ov002Effect *effect, int player, int slot) {
    int id = SLOT(player, slot).card.id;

    if (id == 0) {
        return 0;
    }
    if (Card_IsToken(id) == 0) {
        return 0;
    }
    return Ov002_IsSlotUnaffectedByEffect(effect, player, slot) == 0;
}
