#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_SlotHasEffectKind(int player, int slot, int effectId, int kind);

int Ov002_CanActivateZeroAttackerOnce(Ov002Effect *effect) {
    if (effect->event != 0xd) {
        return 0;
    }
    if (Ov002_SlotHasEffectKind(effect->player, effect->slot, EFFECT_KEY_ONCE_FACE_UP, 3) != 0) {
        return 0;
    }
    {
        int attacker = BATTLE.player;

        if (attacker == 1 - effect->player && BATTLE.other == effect->player &&
                BATTLE.otherSlot == effect->slot) {
            if (Ov002_CanTargetSlot(effect, attacker, BATTLE.slot) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
