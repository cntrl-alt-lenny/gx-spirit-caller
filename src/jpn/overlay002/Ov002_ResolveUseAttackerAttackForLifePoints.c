#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSlotAttack(int player, int slot);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_DealEffectDamage(Ov002Effect *card, int side, int amount);
extern void Ov002_QueueGainLifePoints(int side, int amount);

int Ov002_ResolveUseAttackerAttackForLifePoints(Ov002Effect *effect) {
    int packed;
    int side;
    int index;

    if ((DUEL.flags & 1)) {
        return 0;
    }
    if (!((DUEL.flags >> 1) & 1)) {
        return 0;
    }
    if (Ov002_IsTargetStillThere(effect, 0, 0)) {
        packed = Ov002_GetTargetSlot(effect, 0);
        side = (u8)packed;
        index = (u8)((u16)packed >> 8);
        if (SLOT(side, index).faceUp) {
            switch (effect->id) {
            case ENCHANTED_JAVELIN:
                Ov002_QueueGainLifePoints(effect->player, Ov002_GetSlotAttack(side, index));
                break;
            case MAGIC_CYLINDER:
                if (!Ov002_IsSlotUnaffectedByEffect(effect, side, index)) {
                    Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_NEGATE_ATTACK,
                            index, 0, 0);
                    Ov002_DealEffectDamage(effect, side, Ov002_GetSlotAttack(side, index));
                }
                break;
            case DRAINING_SHIELD:
                if (!Ov002_IsSlotUnaffectedByEffect(effect, side, index)) {
                    Ov002_QueueCommand((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_NEGATE_ATTACK,
                            index, 0, 0);
                    Ov002_QueueGainLifePoints(effect->player, Ov002_GetSlotAttack(side, index));
                }
                break;
            }
        }
    }
    return 0;
}
