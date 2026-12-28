#include "../game/ov002_effect_steps.h"

extern int Card_GetAttackOrUnknown(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int copy);

int Ov002_CanActivateSendMonsterForAttackLimit(Ov002Effect *effect) {
    u32 i;
    int bestAttack = -1;
    int id, attack;
    int slot;

    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            id = DUEL.players[effect->player & 1].hand[i].id;
            attack = Card_GetAttackOrUnknown(id);
            if (Card_IsMonster(id) != 0 && bestAttack < attack && attack != 0xffff) {
                if (Ov002_GoesToGrave(COPY(DUEL.players[effect->player & 1].hand[i])) != 0) {
                    bestAttack = attack;
                }
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    if (bestAttack < 0) {
        return 0;
    }
    effect->targets[2] = bestAttack;
    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
        if (Ov002_EffectFitsSlot(effect, 1 - effect->player, slot) != 0) {
            return 2;
        }
    }
    return 0;
}
