#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanActivateOnOpposingAttack(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern void Ov002_RequestChangeControl(int player, int slot);
extern int Ov002_CanAttack(int player, int slot, int mode); /* whether a monster can still attack */
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_RequestDamageStep(u32 markAttackUsed);

/* Takes control of the targeted monster and makes the attacker attack it. */
int Ov002_ResolveMagicalArmShield(Ov002Effect *effect, Ov002Effect *previous) {
    int player, slot;
    int target = Ov002_GetTargetSlot(effect, 0);

    player = (u8)target;
    slot = (u8)((u16)target >> 8);
    if (effect->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanActivateOnOpposingAttack(effect, previous) == 0) {
            return 0;
        }
        if (DUEL.flags & 1) {
            return 0;
        }
        if (!((DUEL.flags >> 1) & 1)) {
            return 0;
        }
        if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
            return 0;
        }
        if (Ov002_EffectStillFitsSlot(effect, player, slot) == 0) {
            return 0;
        }
        Ov002_QueueAddSlotEffect(player, slot, effect->id, 1, effect->player);
        Ov002_RequestChangeControl(player, slot);
        return 0x7f;
    case 0x7f:
        /* the reply is the slot the monster went to */
        if (DUEL.replyValues[0] == 0xffff) {
            return 0;
        }
        if (Ov002_CanAttack(BATTLE.player, BATTLE.slot, 0) == 0) {
            return 0;
        }
        Ov002_QueueCommand((u16)((1 - effect->player ? DUEL_CMD_PLAYER_BIT : 0) |
                        DUEL_CMD_ATTACK_MONSTER),
                (u16)BATTLE.slot, DUEL.replyValues[0], effect->player);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDamageStep(1);
        return 0;
    }
    return 0;
}
