#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveDestroyTarget(Ov002Effect *effect, Ov002Effect *arg);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_ChangeEquipTarget(u16 equip, u16 target);

/* targets[2] is the option chosen: 1 destroys the target, 2 moves it to this card. */
int Ov002_ResolveCyberRaider(Ov002Effect *effect, Ov002Effect *context) {
    int packed;

    switch (effect->targets[2]) {
    case 1:
        return Ov002_ResolveDestroyTarget(effect, context);
    case 2: {
        Ov002Slot *slots = DUEL.players[effect->player & 1].slots;
        if (effect->copy != COPY(slots[effect->slot].card)) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            packed = Ov002_GetTargetSlot(effect, 0);
            int player = packed & 0xff;
            int slot = ((u16)packed >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                Ov002_ChangeEquipTarget(packed & 0xffff,
                        (u16)((u8)effect->player | ((u8)effect->slot << 8)));
            }
        }
        return 0;
    }
    }
    return 0;
}
