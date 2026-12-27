typedef unsigned short u16;
typedef unsigned char u8;
struct Input { u16 code; u16 side:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int count; };
struct Command { unsigned id:13; unsigned side:1; unsigned rest:18; };
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; } Card021c1e44;
struct node;
struct Node;
extern struct State data_ov002_022ce1a8;
extern u8 data_ov002_022cf0c4[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CountFreeMonsterZones(int);
extern int Ov002_FindFreeMonsterZone(int);
extern int func_ov002_021c1d64(Card021c1e44 *,int,int);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca310(int,int);
extern int Ov002_GetSlotCardId(int player,int slot);
extern void Ov002_ComputeCardStats(int player,int slot,int *ctx);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern u16 Ov002_GetTargetSlot(struct node *,int);
extern int Ov002_IsTargetStillThere(struct Node *self,int idx,int *out);
extern void func_ov002_0227acc8(int player, void *card, int faceUp, int sourceAndFlags);
int func_ov002_02226770(struct Input *self) {
    int pair, side, slot;

    int info[11];
    int a,b,c;
    int value;
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        if (!Ov002_CountFreeMonsterZones(self->side)) return 0;
        if (!Ov002_CanSpecialSummon(self->side)) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
            pair = Ov002_GetTargetSlot((struct node *)self,0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (*(u16 *)(data_ov002_022cf0c4 + (side & 1)*0x868 + slot*20) != 0) {
                if (!func_ov002_021c1d64((Card021c1e44 *)self,side,slot)) {
                    if (func_ov002_021ca310(self->side,Ov002_GetSlotCardId(side,slot))) {
                        struct Command cmd = {0};
                        cmd.id = 0x1602;
                        cmd.side = self->side;
                        data_ov002_022ce1a8.count = Ov002_FindFreeMonsterZone(self->side);
                        func_ov002_0227acc8(self->side,&cmd,1,(self->code << 16) | 1);
                        return 0x7f;
                    }
                }
            }
        }
        break;
    case 0x7f:
        pair = Ov002_GetTargetSlot((struct node *)self,0);
        side = (u8)pair;
        slot = (u8)((u16)pair >> 8);
        Ov002_ComputeCardStats(side,slot,info);
        a = Card_GetType(info[0]);
        b = Card_GetAttribute(info[0]);
        c = Card_GetLevel(info[0]);
        Ov002_QueueAddSlotEffect(self->side,data_ov002_022ce1a8.count,0x1602,5,(u16)((u8)((b & 15) | ((u8)(c & 15)<<4)) | ((u8)a << 8)));
        value = info[7];
        if (value > 0xffff) value = 0xffff;
        Ov002_QueueAddSlotEffect(self->side,data_ov002_022ce1a8.count,0x1602,5,(u16)value);
        value = info[8];
        if (value > 0xffff) value = 0xffff;
        Ov002_QueueAddSlotEffect(self->side,data_ov002_022ce1a8.count,0x1602,5,(u16)value);
        Ov002_QueueAddSlotEffect(side,slot,(u16)((u8)self->side | ((u8)data_ov002_022ce1a8.count << 8)),7,0);
        break;
    }
    return 0;
}


