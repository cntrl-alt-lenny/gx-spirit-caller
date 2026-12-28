#include "../game/ov002_effect_steps.h"

#define RESTORE_MARK EFFECTS.dieAttempt

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern u16 Ov002_FindAttachedUnion(int player, int slot, int requireActive);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_FindFreeMonsterZone(int player);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card,
        int faceUp, int sourceAndFlags);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

/* Restore the TIME_WIZARD marker on the saved slot after requesting the Union summon. */
int Ov002_ResolveCombinationAttack(Ov002Effect *effect, Ov002Effect *previous) {
    int pair = Ov002_GetTargetSlot(effect, 0);
    int side = (u8)pair;
    int index = ((int)(u16)pair >> 8) & 0xff;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_IsTargetStillThere(effect, 0, 0) == 0) {
            return 0;
        }
        effect->targets[1] = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov002_EffectStillFitsSlot(effect, side, index) != 0) {
            pair = Ov002_FindAttachedUnion(side, index, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous) != 0) {
                RESTORE_MARK = Ov002_SlotHasEffect(side, index, TIME_WIZARD);
                EFFECTS.targetIndex = Ov002_FindFreeMonsterZone(effect->player);
                Ov002_StartSpecialSummonAskPosition(side, &DUEL.players[side & 1].slots[index].card,
                        1, 0);
                return 0x7e;
            }
        }
        return 0x7d;
    case 0x7e:
        if (RESTORE_MARK != 0)
            Ov002_QueueAddSlotEffect(effect->player, EFFECTS.targetIndex, TIME_WIZARD, 2, 0);
        return 0x7f;
    case 0x7d:
        if (DUEL.players[side & 1].slots[index].card.id != 0)
            Ov002_QueueCommand((u16)((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_ATTACK_USED),
                    (u16)index, 0, 0);
        Ov002_EndEventGroup();
        return 0;
    default: return 0;
    }
}
