#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* Against an opponent's attack: needs a hand monster that can be Special Summoned. */
int Ov002_CanActivateAHeroEmerges(Ov002Effect *effect, Ov002Effect *context) {
    u32 i;

    if (effect->event != EVENT_ATTACK) {
        return 0;
    }
    if (effect->value == 0) {
        return 0;
    }
    if (BATTLE.player == effect->player) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    for (i = 0; i < DUEL.players[effect->player & 1].handCount; i++) {
        int id = DUEL.players[effect->player & 1].hand[i].id;

        if (Card_IsMonster(id) != 0) {
            if (Ov002_CanSpecialSummonCard(effect->player, id) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
