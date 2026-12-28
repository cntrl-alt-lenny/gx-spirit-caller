#include "../game/ov002_duel.h"
#include "game/ov002_core.h"
#include "../game/ov002_effect.h"

struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;
extern u8 gOv002_Duel_SlotActive[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_IsSlotUnaffectedByEffect(Ov002Effect *effect, int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_GetSlotCardId(int player,int slot);
extern void Ov002_ComputeCardStats(int player,int slot,Ov002CardStats *ctx);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_IsTargetStillThere(Ov002Effect *self, int idx, int *out);
extern void Ov002_StartSpecialSummonAskPosition(int player, struct Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveSummonTargetStatCopy(Ov002Effect *self) {
    int pair, side, slot;

    int info[11];
    int a,b,c;
    int value;
    switch(gOv002_Chain.state) {
    case 0x80:
        if (!Ov002_CountFreeMonsterZones(self->player)) return 0;
        if (!Ov002_CanSpecialSummon(self->player)) return 0;
        if (Ov002_IsTargetStillThere(self,0,0)) {
            pair = Ov002_GetTargetSlot(self,0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (*(u16 *)(gOv002_Duel_SlotActive + (side & 1)*0x868 + slot*20) != 0) {
                if (!Ov002_IsSlotUnaffectedByEffect(self,side,slot)) {
                    if (Ov002_IsSummonTypeAndAttributeAllowed(self->player,Ov002_GetSlotCardId(side,slot))) {
                        Ov002CardWord cmd = {0};
                        cmd.id = 0x1602;
                        cmd.player = self->player;
                        gOv002_Chain.count = Ov002_FindFreeMonsterZone(self->player);
                        Ov002_StartSpecialSummonAskPosition(self->player,&cmd,1,(self->id << 16) | 1);
                        return 0x7f;
                    }
                }
            }
        }
        break;
    case 0x7f:
        pair = Ov002_GetTargetSlot(self,0);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        Ov002_ComputeCardStats(side,slot,(Ov002CardStats *)info);
        a = Card_GetType(info[0]);
        b = Card_GetAttribute(info[0]);
        c = Card_GetLevel(info[0]);
        Ov002_QueueAddSlotEffect(self->player,gOv002_Chain.count,0x1602,5,(u16)((u8)((b & 15) | ((u8)(c & 15)<<4)) | ((u8)a << 8)));
        value = info[7];
        if (value > 0xffff) value = 0xffff;
        Ov002_QueueAddSlotEffect(self->player,gOv002_Chain.count,0x1602,5,(u16)value);
        value = info[8];
        if (value > 0xffff) value = 0xffff;
        Ov002_QueueAddSlotEffect(self->player,gOv002_Chain.count,0x1602,5,(u16)value);
        Ov002_QueueAddSlotEffect(side,slot,(u16)((u8)self->player | ((u8)gOv002_Chain.count << 8)),7,0);
        break;
    }
    return 0;
}


