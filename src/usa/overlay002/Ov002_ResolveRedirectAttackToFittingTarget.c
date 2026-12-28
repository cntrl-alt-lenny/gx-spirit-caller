#include "../game/ov002_effect_steps.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestDamageStep(unsigned int markAttackUsed);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int gOv002_Battle[];

int Ov002_ResolveRedirectAttackToFittingTarget(Ov002Effect *effect) {
    int lo, hi;
    unsigned int packed;
    int player, slot;

    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (DUEL.flags & 1) {
            return 0;
        }
        if (!((DUEL.flags >> 1) & 1)) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(effect, 0, 0)) {
            packed = Ov002_GetTargetSlot(effect, 0);
            lo = packed & 0xff;
            hi = ((u16)packed >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot(effect, lo, hi)) {
                player = gOv002_Battle[0];
                slot = gOv002_Battle[7];
                if (SLOT(player, slot).card.id) {
                    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) |
                            DUEL_CMD_ATTACK_MONSTER), (u16)slot, (u16)hi, (u16)lo);
                    return 0x7f;
                }
            }
        }
        return 0;
    case 0x7f:
        Ov002_RequestDamageStep(1);
        return 0;
    default:
        return 0;
    }
}
