#include "game/ov002_duel.h"

struct Arg { u16 value; u16 side:1; u16 pad:13; u16 flip:1; u16 last:1; };
struct Ov002Self;
struct State { char pad[0x494]; u32 head; u16 entries[128]; char gap[0x10]; int phase; char gap2[0xf0]; int key, param; u32 max; int total; u32 used; int flag; int slots[5]; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
extern Ov002CardWord data_ov002_022cdc88[];

extern int Card_GetAttack(int);
extern int func_02031684(int);
extern void func_ov002_021ae400(int,int);
extern void Ov002_OpenCardList(int,int,int,int);
extern int *Ov002_GetChosenListCard(void);
extern u32 Ov002_FindCard(int);
extern int Ov002_FindSlotByCopy(int);
extern int Ov002_FindInExtraDeck(int,int);
extern int Ov002_FindInHand(u32,u32);
extern Ov002CardWord *Ov002_GetCardWordByCopy(int);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_GetSlotBaseAttack(int,int);
extern void *Ov002_GetCardWord(int,int,int);
extern int Ov002_GetRawCardIdAt(int,int,int);
extern int Ov002_GoesToGrave(int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int,Ov002CardWord *,int);
/* The wrapper's own definition types all three as void *; r0 and r2 carry the integer side and flags. */
extern void Ov002_SendHandCardToGrave(int,void *,int);
extern void Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(int,void *,int);
extern u32 Ov002_MoveSlotsByEffect(struct Arg *,u32,int,int);
extern int Ov002_RemoveSlotsFromPlay(int,int,int);
extern int func_ov002_0223b468(int);
extern void func_ov002_0223b584(void);
extern int func_ov002_0223b5cc(int,int);
extern int func_ov002_0223b6ec(int,int,int);
extern int func_ov002_0223ba28(int,int,int);
extern void *func_ov002_0223ba60(int);
extern int func_ov002_0223bb28(int,int);
/* The original keeps the second incoming argument live in r1 for this call; the callee ignores it. */
extern int func_ov002_0223bdb8(struct Ov002Self *,int);
extern void func_ov002_02254a2c(int);
extern void func_ov002_022592ec(int);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0227adb8(int,void *,int,int);
extern int func_ov002_0229ade0(int,int,int,int);
extern void func_ov002_0229cf10(char *,const char *,int);

static inline int pack(u16 hi, u16 lo) { return lo | (hi << 16); }

/* Location of a ring entry, or 0 when its position is already held by a slot. */
static inline u32 locate(int packed)
{
    int i;
    u32 loc = Ov002_FindCard(packed);
    for (i = 0; i < 5; i++) loc = data_ov002_022ce288.used == data_ov002_022ce288.slots[i] ? 0 : loc;
    return loc;
}

int func_ov002_0223be40(struct Arg *arg, int arg1)
{
    char buf[256];
    int side = arg->side ^ arg->flip;
    int i, index, flags;
    u32 loc, packed;
    unsigned char kind;
    Ov002CardWord *p;

    switch (data_ov002_022ce288.phase) {
    case 0x80:
        if (!func_ov002_0223bdb8((struct Ov002Self *)arg, arg1)) return 0;
        func_ov002_021ae400(arg->side, 0x5b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(side, 6, arg->value, 0);
        return 0x7e;
    case 0x7e: {
        Ov002CardWord *p;
        data_ov002_022ce288.key = ((Ov002CardWord *)Ov002_GetChosenListCard())->id;
        p = (Ov002CardWord *)Ov002_GetChosenListCard();
        data_ov002_022ce288.param = ((Ov002CardWord *)Ov002_GetChosenListCard())->index * 2 + p->player;
        if (!func_ov002_0223bb28(side, data_ov002_022ce288.key)) return 0;
        data_ov002_022ce288.max = func_ov002_0223b468(data_ov002_022ce288.key);
        data_ov002_022ce288.flag = func_02031684(data_ov002_022ce288.key) == 0;
        data_ov002_022ce288.used = 0;
        if (data_ov002_022cd744[side] == 1) return 0x64;
        func_ov002_0223b584();
        if (data_ov002_022ce288.key == 0x1a4e) func_ov002_021ae400(side, 0x5c);
        else {
            func_ov002_0229cf10(buf, (const char *)12, data_ov002_022ce288.max);
            func_ov002_021ae400(side, (int)buf);
        }
        return 0x7d;
    }
    case 0x7d:
        func_ov002_022592ec((int)func_ov002_0223ba28);
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked()) {
            int card;
            int packed;
            Ov002CardWord *p;
            u32 n;
            if (data_ov002_022cf16c.selectedArea <= 4) card = Ov002_GetSlotCardId(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            else card = Ov002_GetRawCardIdAt(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea, data_ov002_022cf16c.selectedIndex);
            p = Ov002_GetCardWord(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea, data_ov002_022cf16c.selectedIndex);
            packed = ((Ov002CardWord *)Ov002_GetCardWord(data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea, data_ov002_022cf16c.selectedIndex))->index * 2 + p->player;
            if (Ov002_FindInHand(side, packed) >= 0) func_ov002_0223b5cc(card, 1);
            else func_ov002_0223b6ec(side, data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex, 1);
            /* The store is into the same struct, so the count is read again after it. */
            data_ov002_022ce288.entries[(data_ov002_022ce288.head + data_ov002_022ce288.used) & 127] = packed;
            n = data_ov002_022ce288.used;
            data_ov002_022cdc88[n] = *Ov002_GetCardWordByCopy(packed);
            func_ov002_0229ade0(0x2b, data_ov002_022cf16c.selectedPlayer, data_ov002_022cf16c.selectedArea, pack(n, packed));
            data_ov002_022ce288.used++;
            if (data_ov002_022ce288.used < data_ov002_022ce288.max) return 0x7d;
            if (data_ov002_022ce288.key == 0x1a4e) {
                data_ov002_022ce288.slots[1] = 7;
                if (func_ov002_0223ba60(side)) return 0x7d;
                data_ov002_022ce288.max = data_ov002_022ce288.used;
            }
            data_ov002_022ce288.used = 0;
            return 0x64;
        }
        if (data_ov002_022ce288.key == 0x1a4e && data_ov002_022ce288.used >= 2) {
            data_ov002_022ce288.max = data_ov002_022ce288.used;
            data_ov002_022ce288.used = 0;
            return 0x64;
        }
        func_ov002_0229ade0(0x2c, 0, 0, 0);
        return 0x80;
    case 0x64:
        if (data_ov002_022ce288.used == 0) {
            u32 mask = 0;
            for (i = 0; i < (int)data_ov002_022ce288.max; i++) {
                int loc = Ov002_FindCard(data_ov002_022ce288.entries[(data_ov002_022ce288.head + i) & 127]);
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4b, (unsigned char)((u16)loc >> 8), i, data_ov002_022ce288.entries[(data_ov002_022ce288.head + i) & 127]);
            }
            data_ov002_022ce288.total = 0;
            for (i = 0; i < 5; i++) data_ov002_022ce288.slots[i] = 0xffff;
            for (i = 0; i < (int)data_ov002_022ce288.max; i++) {
                int loc = Ov002_FindSlotByCopy(data_ov002_022ce288.entries[(data_ov002_022ce288.head + i) & 127]);
                if (loc >= 0) {
                    int slot = (unsigned char)((u16)loc >> 8);
                    data_ov002_022ce288.slots[slot] = i;
                    mask |= 1 << (slot + side * 16);
                    if (data_ov002_022ce288.key == 0x18fb) data_ov002_022ce288.total += Ov002_GetSlotBaseAttack(side, slot);
                }
            }
            switch (arg->value) {
            case 0x149c: case 0x1920: case 0x1921: case 0x1a7f:
                Ov002_RemoveSlotsFromPlay((int)arg, mask, 0x20);
                break;
            default:
                Ov002_MoveSlotsByEffect(arg, mask, 14, 0x20);
                break;
            }
        }
        while (data_ov002_022ce288.used < data_ov002_022ce288.max) {
            packed = data_ov002_022ce288.entries[(data_ov002_022ce288.head + data_ov002_022ce288.used) & 127];
            loc = locate(packed);
            kind = (u16)loc >> 8;
            if (kind == 11) {
                index = (u16)(loc >> 16);
                flags = Ov002_GoesToGrave(packed) ? 0x20 : 0x10;
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4c, 11, data_ov002_022ce288.used, packed);
                func_ov002_02254a2c(side);
                if (arg->value == 0x149c) {
                    p = &data_ov002_022cf16c.players[side & 1].hand[index];
                    Ov002_QueueRemoveFromPlayByHandCopy(side, p, flags);
                } else {
                    p = &data_ov002_022cf16c.players[side & 1].hand[index];
                    Ov002_SendHandCardToGrave(side, p, flags);
                }
                if (data_ov002_022ce288.key == 0x18fb) data_ov002_022ce288.total += Card_GetAttack(p->id);
                data_ov002_022ce288.used++;
                return 0x64;
            } else if (kind == 14) {
                index = (u16)(loc >> 16);
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4c, 14, data_ov002_022ce288.used, packed);
                p = &data_ov002_022cf16c.players[side & 1].grave[index];
                Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(side, p, 0x10);
                if (data_ov002_022ce288.key == 0x18fb) data_ov002_022ce288.total += Card_GetAttack(p->id);
                data_ov002_022ce288.used++;
                return 0x64;
            } else {
                data_ov002_022ce288.used++;
            }
        }
        return 0x63;
    case 0x63:
        Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4d, data_ov002_022ce288.key, data_ov002_022ce288.param, data_ov002_022ce288.max);
        index = Ov002_FindInExtraDeck(side, data_ov002_022ce288.param);
        func_ov002_0227adb8(side, &data_ov002_022cf16c.players[side & 1].extra[index], 1, (arg->value << 16) | 1);
        return 0;
    }
    return 0;
}
