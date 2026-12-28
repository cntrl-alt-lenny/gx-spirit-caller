#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonsters(int player);
extern void *Ov002_GetCardWord(int player, int area, int index);

/* The player needs a monster, and every other card in hand must be the player's own. */
int Ov002_CanActivateMonsterRecovery(Ov002Effect *effect) {
    u32 i;

    if (Ov002_CountMonsters(effect->player) == 0) {
        return 0;
    }
    for (i = 0; i < DUEL.players[effect->player & 1].handCount; i++) {
        if (effect->copy != COPY(DUEL.players[effect->player & 1].hand[i])) {
            if (effect->player !=
                ((Ov002CardWord *)Ov002_GetCardWord(effect->player, HAND, i))->player) {
                return 0;
            }
        }
    }
    return 1;
}
