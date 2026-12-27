#include "../game/ov002_effect_steps.h"

extern void Ov002_FlipCardByEffect(Ov002Effect *self, int, int, int);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);
extern int func_ov002_021b8f20(int player, int slot);
extern int Ov002_IsFaceUpEffectMonster(void *self, int player, int idx);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());

int Ov002_ResolveFlipAndCountEffectMonsters(Ov002Effect *effect) {
    int i, player, j, count;
    Ov002CardWord *id;
    char *base;
    count = Ov002_CountSlotsWhere(effect, Ov002_IsFaceUpEffectMonster);
    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        base = ((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player);
        id = (Ov002CardWord *)(base + 0x30);
        for (j = 0; j < 5; j++) {
            if (id->id && *(u16 *)(base + 0x38) == 0 && *(u16 *)(base + 0x36) != 0) {
                Ov002_FlipCardByEffect(effect, player, j, 2);
                if (func_ov002_021b8f20(player, j)) {
                    count++;
                }
            }
            id = (Ov002CardWord *)((char *)id + 0x14);
            base += 0x14;
        }
    }
    switch (effect->id) {
    case CEASEFIRE:
        Ov002_DealEffectDamage(effect, 1 - effect->player, count * 500);
        break;
    case THE_SPELL_ABSORBING_LIFE:
        Ov002_QueueGainLifePoints(effect->player, count * 400);
        break;
    }
    return 0;
}
