#include "../game/ov002_effect.h"

extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_RequestDiscard(int player, int count, int monstersOnly, int opposingEffect);

/* effect is a link of the chain: while unk5 is set, the record behind it can change who takes the
 * damage. */
int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount) {
    if (effect->unk5) {
        switch (effect[1].id) {
        case 0x156e:
            if (side == effect[1].player) {
                effect->unk5 = 0;
                return Ov002_DealEffectDamage(effect, 1 - side, amount);
            }
            break;
        case 0x15a7:
            if (side == effect[1].player)
                return Ov002_DealEffectDamage(effect, 1 - side, amount);
            break;
        case 0x15ab:
            if (side == effect[1].player) {
                Ov002_RequestDiscard(1 - side, 1, 0, (1 - side) != effect->player);
                return 0;
            }
            break;
        case 0x198f:
            return 0;
        }
    }
    return Ov002_QueueLoseLifePointsByEffect(side, amount,
            side != (effect->player ^ effect->swapPlayer), effect->id);
}
