struct Ov002CardWord;
#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state; int slot; int flag; };
extern struct State gOv002_Chain;

extern u16 Ov002_GetTargetSlot(Ov002Effect *, int);
extern int Ov002_IsTargetStillThere(Ov002Effect *effect, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern u16 Ov002_FindAttachedUnion(int player, int slot, int requireActive);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(Ov002Effect *effect,
        Ov002Effect *unusedContext);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_ResolveCombinationAttack(Ov002Effect *self, Ov002Effect *arg) {
    int pair = Ov002_GetTargetSlot(self, 0);
    int side = (u8)pair;
    int index = ((int)(u16)pair >> 8) & 0xff;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere(self, 0, 0) == 0) return 0;
        self->targets[1] = 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov002_EffectStillFitsSlot(self, side, index) != 0) {
            pair = Ov002_FindAttachedUnion(side, index, 0);
            side = (u8)pair;
            index = ((int)(u16)pair >> 8) & 0xff;
            if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg) != 0) {
                gOv002_Chain.flag = Ov002_SlotHasEffect(side, index, 0xfb6);
                gOv002_Chain.slot = Ov002_FindFreeMonsterZone(self->player);
                Ov002_StartSpecialSummonAskPosition(side, &gOv002_Duel.players[side & 1].slots[index].card, 1, 0);
                return 0x7e;
            }
        }
        return 0x7d;
    case 0x7e:
        if (gOv002_Chain.flag != 0)
            Ov002_QueueAddSlotEffect(self->player,gOv002_Chain.slot, 0xfb6, 2, 0);
        return 0x7f;
    case 0x7d:
        if (gOv002_Duel.players[side & 1].slots[index].card.id != 0)
            Ov002_QueueCommand((u16)((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SET_ATTACK_USED),
                    (u16)index, 0, 0);
        Ov002_EndEventGroup();
        return 0;
    default: return 0;
    }
}
