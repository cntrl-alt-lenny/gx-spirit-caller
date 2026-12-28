#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

/* During an attack: the attacker is face-up and this card can target it. */
int Ov002_CanActivateMaskOfWeakness(Ov002Effect *effect) {
    int event = effect->event;
    int player = BATTLE.player;
    int slot = BATTLE.slot;

    /* Written with || the test compiles to other instructions. */
    if (!(event != EVENT_ATTACK && event != EVENT_REPLY && event != EVENT_BEFORE_CALCULATION)) {
        if (DUEL.players[player & 1].slots[slot].card.id != 0) {
            if (DUEL.players[player & 1].slots[slot].faceUp != 0) {
                if (Ov002_CanTargetSlot(effect, player, slot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
