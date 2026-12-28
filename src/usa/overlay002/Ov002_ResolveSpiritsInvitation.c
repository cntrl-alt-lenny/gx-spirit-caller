#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern int Ov002_ReturnSlotToHand(Ov002Effect *effect, int player, int slot);

int Ov002_ResolveSpiritsInvitation(Ov002Effect *effect, Ov002Effect *context) {
    u16 target;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateEffect(effect, context) != 0) {
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_RequestChooseEffectTarget(1 - effect->player, effect->id, 0);
        return 0x7e;
    case 0x7e: {
        target = DUEL.replyValues[0];
        Ov002_ReturnSlotToHand(effect, target & 0xff, (target >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}
