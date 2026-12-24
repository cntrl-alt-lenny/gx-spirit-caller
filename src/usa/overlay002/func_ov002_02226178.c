#include "../game/ov002_duel.h"

struct Input { u16 code; u16 side:1; u16 kind:5; u16 pad:10; u16 skip:6; u16 number:9; u16 rest:1; };
struct State { char pad[0x5a8]; int state; int count; };
struct node; struct Node;
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd65c[];
extern void func_ov002_021b0b24(int,int);
extern int Ov002_FindFreeMonsterZone(int);
extern int Ov002_FindFreeSpellZone(int);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueLinkSlots(int,int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern int func_ov002_021dec64(int,int,int,int,int);
extern int func_ov002_021e788c(struct Input *,int,int);
extern u16 Ov002_GetTargetSlot(struct node *,int);
extern int Ov002_IsTargetStillThere(struct Node *,int,int *);
extern void func_ov002_0227ab74(int,Ov002CardWord *,int,int,unsigned);
int func_ov002_02226178(struct Input *self, int unused1) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80: {
        unsigned kind = self->kind; unsigned side = self->side;
        unsigned number = self->number;
        Ov002Slot *row = data_ov002_022cf08c.players[side & 1].slots;
        if (number != row[kind].card.index * 2 + row[kind].card.player) return 0;
        if (kind <= 4) {
            if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
                int pair = Ov002_GetTargetSlot((struct node *)self,0);
                int low = (u8)pair;
                int high = (u8)((u16)pair >> 8);
                data_ov002_022ce1a8.count = Ov002_FindFreeSpellZone(self->side);
                if (func_ov002_021e788c(self,low,high) == 1 && data_ov002_022ce1a8.count >= 0) {
                    func_ov002_021dec64((int)self,self->side,self->kind,self->side,data_ov002_022ce1a8.count);
                    Ov002_QueueLinkSlots(self->side,(u16)((u8)self->side | ((u8)data_ov002_022ce1a8.count << 8)),(u16)((u8)low | ((u8)high << 8)),11);
                    return 0x7f;
                }
            }
        } else {
            data_ov002_022ce1a8.count = Ov002_FindFreeMonsterZone(side);
            if (Ov002_CanSpecialSummon(self->side)) {
                if (data_ov002_022ce1a8.count >= 0) {
                    func_ov002_0227ab74(self->side,&data_ov002_022cf08c.players[self->side & 1].slots[self->kind].card,1,0,0);
                } else {
                    Ov002_DestroySlotByCardId(self->side,self->kind,0,0);
                }
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        Ov002_QueueAddSlotEffect(self->side,data_ov002_022ce1a8.count,0xfb6,2,0);
        if (self->code != data_ov002_022cf08c.records[self->number].id) {
            Ov002_DestroySlotByCardId(self->side,data_ov002_022ce1a8.count,0,0);
        }
        if (self->side == data_ov002_022cd65c[1]) {
            if (data_ov002_022ce1a8.count >= 5) func_ov002_021b0b24(0x30,1);
            func_ov002_021b0b24(0x31,1);
        }
        return 0;
    }
    return 0;
}
