#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_IsNormalMonsterInSlot(int player, int slot);

/* Answers an attack on the player's own face-up Normal Monster. */
int Ov002_CanActivateJustiBreak(Ov002Effect *effect) {
    int player, slot;

    if (effect->event == EVENT_ATTACK && effect->value != 0) {
        player = BATTLE.other;
        slot = BATTLE.otherSlot;
        if (player == effect->player && BATTLE.direct == 0) {
            if (DUEL.players[player & 1].slots[slot].faceUp != 0) {
                if (Ov002_IsNormalMonsterInSlot(player, slot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
