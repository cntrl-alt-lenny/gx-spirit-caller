#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_RequestDamageStep(unsigned int markAttackUsed);

int Ov002_ResolveRedirectAttackToStoredTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (effect->effectNegated) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            int result = Ov002_GetTargetSlot(effect, 0);
            int targetPlayer = result & 0xff;
            int targetSlot = ((int)(u16)result >> 8) & 0xff;
            Ov002_QueueCommand((1 - effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                    DUEL_CMD_ATTACK_MONSTER, BATTLE.slot, targetSlot, targetPlayer);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        Ov002_RequestDamageStep(1);
        return 0;
    }
    return 0;
}
