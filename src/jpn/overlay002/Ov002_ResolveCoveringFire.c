#include "../game/ov002_battle.h"
#include "../game/ov002_effect_steps.h"

extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_TryAddSlotEffect(Ov002Effect *effect, int player, int slot, u16 keyOrSource,
        u16 kindAndParameter, u16 value);

/* Tries to add the ATK of the targeted monster to that of the attacked one. */
int Ov002_ResolveCoveringFire(Ov002Effect *effect, Ov002Effect *context) {
    int battlePlayer = BATTLE.other;
    int battleSlot = BATTLE.otherSlot;
    int packed, player, slot;

    if (Ov002_RunCanActivateTest(effect, context) == 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0) != 0) {
        packed = Ov002_GetTargetSlot(effect, 0);
        player = packed & 0xff;
        slot = ((u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
            Ov002_TryAddSlotEffect(effect, battlePlayer, battleSlot, effect->id, 4,
                    (u16)Ov002_GetSlotAttack(player, slot));
        }
    }
    return 0;
}
