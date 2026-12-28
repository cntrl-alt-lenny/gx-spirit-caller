#include "../game/ov002_effect_steps.h"

extern int Ov002_CanTribute(int tributingPlayer, int player, int slot);

/* In the standby phase this card needs flag 5 of its slot and must be free to be tributed.
 * Any other event is accepted. */
int Ov002_CanActivateJigenBakudan(Ov002Effect *effect) {
    if (effect->event == EVENT_STANDBY) {
        int player = effect->player;
        int slot = effect->slot;

        if (((SLOT(player, slot).flags >> 5) & 1) == 0) {
            return 0;
        }
        if (Ov002_CanTribute(player, player, slot) == 0) {
            return 0;
        }
    }
    return 1;
}
