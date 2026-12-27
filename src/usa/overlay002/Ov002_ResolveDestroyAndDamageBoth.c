#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

#define LOW13(x) (((unsigned)((x) << 19)) >> 19)

extern int Ov002_GetSlotAttack(int, int);
extern int Ov002_TryDestroyFirstTarget(void *self);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void func_ov002_021e2b6c(void);
extern void func_ov002_021e2a4c(void);

int Ov002_ResolveDestroyAndDamageBoth(Ov002Effect *effect) {
    int target;
    unsigned short location;
    int player, side, slot;
    int damage;
    int id;
    unsigned short faceUp;

    if (effect->effectNegated) {
        return 0;
    }
    if (!Ov002_IsTargetStillThere(effect, 0, &target)) {
        goto ret0;
    }
    player = target & 0xff;
    side = player & 1;
    location = (unsigned short)target;
    slot = (location >> 8) & 0xff;
    id = LOW13(*(volatile unsigned int *)((((char *)&DUEL) + side * (int)sizeof(Ov002Player) +
            0x30) + slot * 20));

    if (!id) {
        goto ret0;
    }
    faceUp = *(unsigned short *)(data_ov002_022cf0c4 + side * (int)sizeof(Ov002Player) + slot * 20);
    if (!faceUp) {
        goto ret0;
    }
    if (effect->id == RING_OF_DESTRUCTION) {
        damage = Ov002_GetSlotAttack(player, slot);
    } else {
        damage = 1000;
    }
    func_ov002_021e2a4c();
    if (Ov002_TryDestroyFirstTarget(effect)) {
        Ov002_DealEffectDamage(effect, 1 - effect->player, damage);
        Ov002_DealEffectDamage(effect, effect->player, damage);
    }
    func_ov002_021e2b6c();
    return 0;
ret0:
    return 0;
}
