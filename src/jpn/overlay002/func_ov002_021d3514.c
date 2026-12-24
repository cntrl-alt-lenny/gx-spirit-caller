#include "../game/ov002_duel.h"

struct Packed { u16 player:1; u16 kind:5; u16 extra:8; u16 flag:1; u16 top:1; };
struct State { u16 f0; struct Packed f2; u16 f4,f6; char pad[0x804]; int f80c,f810,f814; Ov002CardWord f818; };
extern struct State data_ov002_022ce870;

extern Ov002CardWord data_ov002_022cf088;
extern int data_ov002_022cd65c[];

extern int Ov002_IsScreenCommandBusy(int);
extern u32 Ov002_FindCard(int);
extern void *Ov002_GetCardWord(int,int,int);
extern void Ov002_CopyCardWord(int *,const int *);
extern void func_ov002_021b0b24(int,int);
extern int Ov002_GetBattlePositionAt(int,int,int);
extern int func_ov002_021c97ac(int,int,int);
extern void Ov002_RemoveCardAt(int,int,int);
extern void Ov002_PlaceCardAt(int,int,int,Ov002CardWord *);
extern void Ov002_WriteSlotFlag(int,int,int,int);
extern int func_ov002_0229acd0(int,int,int,int);
extern void func_ov002_021b1e40(int,int,int,int,int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int func_ov002_021b3d48(int,int,int);
void func_ov002_021d3514(void) {
    int id = data_ov002_022ce870.f4;
    struct Packed input = data_ov002_022ce870.f2;
    int player = input.player;
    int kind = input.kind;
    int card = data_ov002_022cf08c.records[id].id;
    int flag = input.flag;
    int top = input.top;
    int hasextra = input.extra != 0;
    int arg = data_ov002_022ce870.f6;
    struct Packed src,dst;
    switch (data_ov002_022ce870.f810) {
    case 0: {
        u32 value;
        int sourceKind;
        int high,low;
        int *p;
        if (Ov002_IsScreenCommandBusy(-1) != 0) return;
        value = Ov002_FindCard(id);
        low = (u16)value;
        sourceKind = (low >> 8) & 0xff;
        high = (u16)(value >> 16);
        p = Ov002_GetCardWord((unsigned char)value,data_ov002_022ce870.f814 = (u16)sourceKind,(u16)high);
        *p &= ~0x80000;
        *p &= ~0x20000;
        *p &= ~0x100000;
        *p &= ~0x200000;
        Ov002_CopyCardWord((int *)&data_ov002_022cf088,p);
        if (player == data_ov002_022cd65c[1] && (unsigned char)sourceKind == 14)
            func_ov002_021b0b24(0x1b,1);
        src.player = (unsigned char)value;
        src.kind = (unsigned char)sourceKind;
        src.extra = (u16)high;
        src.top = (u16)Ov002_GetBattlePositionAt(src.player,src.kind,src.extra);
        src.flag = (u16)func_ov002_021c97ac(src.player,src.kind,src.extra);
        dst.player = (u16)player;
        dst.kind = (u16)kind;
        dst.extra = 0;
        dst.top = (u16)top;
        dst.flag = (u16)flag;
        if (src.kind <= 10) data_ov002_022cf08c.records[id].count = (u16)(data_ov002_022cf08c.records[id].count + 0xffff);
        Ov002_RemoveCardAt(src.player,src.kind,src.extra);
        Ov002_PlaceCardAt(dst.player,dst.kind,(u16)((unsigned char)flag | ((unsigned char)top << 8)),&data_ov002_022cf088);
        Ov002_WriteSlotFlag(player,kind,2,1);
        func_ov002_0229acd0(0x18,(u16)(data_ov002_022ce870.f818.index * 2 + data_ov002_022ce870.f818.player) | 0x20000,*(u16 *)&src,*(u16 *)&dst);
        Ov002_WriteSlotFlag(player,kind,8,1);
        data_ov002_022ce870.f810++;
        break;
    }
    case 1:
        if (hasextra) {
            switch (card) {
            case 0x13a6: func_ov002_021b1e40(player,kind,5,card,0); break;
            case 0x1472: case 0x1636: case 0x172f: case 0x1809: case 0x1aca:
                func_ov002_021b1e40(player,kind,5,0x1472,arg);
                data_ov002_022cf08c.players[player & 1].slots[kind].flags |= 0x400;
                break;
            case 0x18b4: case 0x18fb: case 0x1a4e:
                data_ov002_022cf08c.players[player & 1].slots[kind].counter = arg;
                break;
            }
        }
        if (data_ov002_022cf08c.phase == 2)
            data_ov002_022cf08c.players[data_ov002_022cf08c.turnPlayer & 1].slots[11].flags |= 0x100000;
        if (data_ov002_022ce870.f814 == 11 && Ov002_SlotHasEffect(player,11,0x15c7)) {
            int result = func_ov002_021b3d48(player,11,0x15c7);
            func_ov002_021b1e40(player,kind,1,0x15c7,result);
        }
        func_ov002_0229acd0(0x24,0,0,0);
        {
            Ov002CardWord *r = &data_ov002_022cf08c.players[player & 1].slots[kind].card;
            u16 packed = (player & 1) | ((kind & 31) << 1) | ((flag & 1) << 14) | ((top & 1) << 15);
            func_ov002_0229acd0(0x34,packed,r->index * 2 + r->player,0);
        }
        data_ov002_022ce870.f810++;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(0x34) == 0) data_ov002_022ce870.f80c = 0;
        break;
    }
}
