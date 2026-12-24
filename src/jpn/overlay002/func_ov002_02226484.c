#include "../game/ov002_duel.h"

struct Input { u16 code; u16 side:1; u16 pad:11; u16 mode:2; u16 rest:2; char gap[16]; unsigned flags; };
struct State { char pad[0x5a8]; int state; int count; };
struct node;
struct Node;

extern struct State data_ov002_022ce1a8;
extern int Card_IsMonster(int);
extern int Card_IsToken(int);
extern unsigned Ov002_FindCard(unsigned);
extern int Ov002_FindFreeMonsterZone(int);
extern int Ov002_GetSlotController(int,int,int);
extern void Ov002_QueueMoveCopyRemovedToGrave(unsigned,unsigned);
extern void Ov002_QueueMoveCopyToSlotWithEffects(int,int,int,int,int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern int Ov002_RemoveSlotAndKeepEffects(struct Input *,int,int,int);
extern void Ov002_AddPlayerEffect(int,int,int,int);
extern void Ov002_QueueSetSlotFlag(int,int,int,int);
extern u16 Ov002_GetTargetSlot(struct node *,int);
extern int Ov002_IsTargetStillThere(struct Node *,int,int *);
extern int func_ov002_02257564(int,int,int);
int func_ov002_02226484(struct Input *self) {

    if (self->mode == 0) {
        if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
            int pair = Ov002_GetTargetSlot((struct node *)self,0);
            int side = (u8)pair;
            int slot = (u8)((u16)pair >> 8);
            if (func_ov002_02257564((int)self,side,slot)) {
                Ov002Slot *row = data_ov002_022cf08c.players[side & 1].slots;
                int number = row[slot].card.index * 2 + row[slot].card.player;
                if (!Ov002_RemoveSlotAndKeepEffects(self,side,slot,0x2000)) return 0;
                if (!Card_IsToken(row[slot].card.id)) {
                    u16 value = data_ov002_022cf08c.players[side & 1].slots[slot].value;
                    Ov002_AddPlayerEffect(self->side,self->code,1,(u16)(Ov002_GetSlotController(side,slot,1) * 4 + number * 8 + value * 2 + 1));
                }
            }
        }
        return 0;
    } else {
        int side = (self->code == 0x1a02) ^ self->side;
        unsigned slot = self->flags >> 3;
        unsigned c = ((self->flags >> 2) & 1);
        unsigned b = ((self->flags >> 1) & 1);
        unsigned a = (self->flags & 1);
        unsigned pair = Ov002_FindCard(slot);
        int id = data_ov002_022cf08c.records[slot].id;
        switch (data_ov002_022ce1a8.state) {
        case 0x80: {
            int low = (u8)pair;
            int count = Ov002_FindFreeMonsterZone(side);
            int hi = (u8)((u16)pair >> 8);
            data_ov002_022ce1a8.count = count;
            if (hi != 15) return 0;
            if (count < 0) {
                Ov002_QueueMoveCopyRemovedToGrave(low,slot);
                return 0;
            }
            Ov002_QueueMoveCopyToSlotWithEffects(low,15,slot,side,count,a,b);
            return 0x7f;
        }
        case 0x7f:
            if (!Card_IsMonster(id)) {
                Ov002_DestroySlotByCardId(side,data_ov002_022ce1a8.count,0,self->code);
            } else if (side != c) {
                Ov002_QueueSetSlotFlag(side,data_ov002_022ce1a8.count,0,!(data_ov002_022cf08c.players[side & 1].slots[data_ov002_022ce1a8.count].flags & 1));
            }
            return 0;
        }
    }
    return 0;
}
