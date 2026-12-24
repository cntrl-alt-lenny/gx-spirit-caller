typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 id:13; u32 side:1; u32 pad:8; u32 index:8; u32 rest:2; u32 tail[4]; } Obj;
typedef struct { int amount, side, slot, target, pos; } Args;
typedef struct { int p0[4]; int id; int p14[4]; int kind; int p28[4]; } State;
typedef union { u32 packed; struct { u32 amount:16; u32 side:1; u32 slot:4; u32 target:1; u32 pos:4; u32 mode:1; u32 unused:5; } b; } Event;
typedef struct { char pad[48]; Obj cards[12]; char tail[1864]; } Player;
extern int data_ov002_022cd3f4[];
extern State data_ov002_022cd420[];
extern char data_ov002_022cd428[];
extern Player data_ov002_022cf16c[];
extern char data_ov002_022cf1ac[];
extern char data_ov002_022d016c[];
extern int func_ov002_021b33b0(int,int,int,int);
extern u16 func_ov002_021b3958(int,int);
extern u16 func_ov002_021b39c4(int,int,int);
extern int func_ov002_021b3fd8(int,int,int,int);
extern int func_ov002_021b9ecc(int,int);
extern int func_ov002_021baca8(int,int,int);
extern void func_ov002_021d479c(u16,u16,u16,u16);
extern void func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021df62c(int,int,int);
extern int func_ov002_021df938(int,int,int,int);
extern int func_ov002_021e30b4(int,int,int);
extern void func_ov002_02244fe4(int,u32);
#define CARD(p,s) (data_ov002_022cf16c[(p) & 1].cards[s])
#define INDEX(c) ((c).index * 2 + (c).side)
#define PACK(p,s,id) (((u32)(p) << 31 & 0x80000000) | 0x1e200000 | ((u32)(s) << 16 & 0x1f0000) | (u16)(id))
static inline u32 Pack(u32 p, u32 s, u16 id) {
    return ((p << 31) & 0x80000000) | 0x1e200000 | ((s << 16) & 0x1f0000) | id;
}
void func_ov002_021dfa80(Args *a) {
    int i, j, s;
    int same = 0;
    int side = data_ov002_022cd3f4[0];
    int target;
    int id;
    State *state;
    Event e;
    u32 amount;
    if (a->side == side && a->slot == data_ov002_022cd3f4[7]) same = 1;
    if (same == 0) side = 1 - side;
    state = &data_ov002_022cd420[side];
    target = a->target;
    id = state->id;
    amount = a->amount;
    if (amount == 0) return;
    if (amount > 0xffff) amount = 0xffff;
    e.b.amount = amount;
    e.b.side = a->side;
    e.b.slot = a->slot;
    e.b.target = a->target;
    e.b.pos = a->pos;
    e.b.mode = data_ov002_022cd3f4[2];
    func_ov002_021d479c((u16)((target ? 0x8000 : 0) | 0x25), (u16)e.b.amount, 1, (u16)id);
    if (e.b.side != e.b.target) {
        switch (id) {
        case 0x1814:
            if (data_ov002_022cd3f4[2] != 0)
                func_ov002_021d59cc(a->side, a->slot, 0x1814, 0x22, 0);
            break;
        case 0x1596: case 0x1598: case 0x15d0: case 0x182d: case 0x19cf: case 0x1a1f:
            if (data_ov002_022cd3f4[2] == 0) break;
        case 0x178c: case 0x15de: case 0x14ff: case 0x1501: case 0x1502: case 0x1504: case 0x1506:
        case 0x1018: case 0x1082: case 0x11b1: case 0x12a7: case 0x139f: case 0x13b2: case 0x1480:
        case 0x1522: case 0x1531: case 0x1532: case 0x1563: case 0x1564: case 0x15b9:
        case 0x161e: case 0x1656: case 0x1685: case 0x1686: case 0x168b: case 0x16bd: case 0x1746: case 0x178a:
        case 0x183c: case 0x1891: case 0x1967: case 0x19ca: case 0x1b4f:
            {
                int s = a->side;
                Obj *p = data_ov002_022cf16c[s & 1].cards;
                func_ov002_021e30b4(PACK(s, a->slot, id), (u16)INDEX(p[a->slot]), *(u32 *)&e);
            }
            break;
        case 0xfcb:
            if (e.b.mode == 0 && *(int *)(data_ov002_022cd428 + (1 - a->side) * 0x38) != 0) {
                for (i = 5; i < 10; i++) {
                    if (func_ov002_021baca8(1 - target, i, 0x187d) != 0)
                        func_ov002_021e30b4(PACK(1 - target, i, CARD(1 - target, i).id), (u16)INDEX(CARD(1 - target, i)), *(u32 *)&e);
                }
            }
            break;
        }
        for (i = 5; i < 10; i++) {
            if (func_ov002_021baca8(1 - target, i, 0x130c) != 0)
                func_ov002_021e30b4(PACK(1 - target, i, CARD(1 - target, i).id), (u16)INDEX(CARD(1 - target, i)), *(u32 *)&e);
        }
        for (i = 5; i < 10; i++) {
            if (func_ov002_021baca8(1 - target, i, 0x1720) != 0)
                func_ov002_021e30b4(PACK(1 - target, i, CARD(1 - target, i).id), (u16)INDEX(CARD(1 - target, i)), *(u32 *)&e);
        }
    }
    if (func_ov002_021b3fd8(a->side, a->slot, 0x1511, e.b.target) != 0)
        func_ov002_021e30b4(((u32)(1 - e.b.target) << 31 & 0x80000000) | 0x1e501511, 0, *(u32 *)&e);
    for (i = 5; i < 10; i++) {
        if (func_ov002_021baca8(1 - target, i, 0x14ed) != 0 && func_ov002_021b33b0(1 - target, i, a->side, a->slot) != 0)
            func_ov002_021e30b4(PACK(1 - target, i, CARD(1 - target, i).id), (u16)INDEX(CARD(1 - target, i)), *(u32 *)&e);
    }
    if (state->kind == 11) {
        for (i = 5; i < 10; i++) {
            if (func_ov002_021baca8(1 - target, i, 0x187b) != 0)
                func_ov002_021e30b4(PACK(1 - target, i, CARD(1 - target, i).id), (u16)INDEX(CARD(1 - target, i)), *(u32 *)&e);
        }
    }
    {
        int slot;
        int value = func_ov002_021b39c4(a->side, a->slot, 1);
        if (value != 0xffff) {
            s = (u8)value;
            slot = (u8)(value >> 8);
            switch (CARD(s, slot).id) {
            case 0x15d6:
            case 0x15d7:
                if (s != e.b.target)
                    func_ov002_021e30b4(PACK(s, slot, CARD(s, slot).id), (u16)INDEX(CARD(s, slot)), *(u32 *)&e);
                break;
            }
        }
    }
    if ((*(u32 *)(data_ov002_022cf1ac + (a->target & 1) * 0x868 + a->pos * 20) >> 6 & 1) == 0 &&
        func_ov002_021b9ecc(a->target, a->pos) == 0x1281 && func_ov002_021b3958(a->target, a->pos) != 0xffff) {
        Obj *p = data_ov002_022cf16c[a->target & 1].cards;
        func_ov002_021df62c(a->target, a->pos, INDEX(p[a->pos]));
        func_ov002_021df938(1 - a->target, e.b.amount, 1, 0x1281);
    }
    if (data_ov002_022cd3f4[2] != 0) {
        for (j = 0; j < 2; j++) {
            int i;
            s = *(int *)(data_ov002_022d016c + 0xcec) ^ j;
            for (i = 5; i < 10; i++) {
                if (func_ov002_021baca8(s, i, 0x17b5) != 0)
                    func_ov002_021e30b4(PACK(s, i, 0x17b5), (u16)INDEX(CARD(s, i)), *(u32 *)&e);
            }
        }
    }
    for (j = 0; j < 2; j++) {
        int i;
        s = *(int *)(data_ov002_022d016c + 0xcec) ^ j;
        for (i = 5; i < 10; i++) {
            if (func_ov002_021baca8(s, i, 0x171e) != 0)
                func_ov002_021e30b4(PACK(s, i, 0x171e), (u16)INDEX(CARD(s, i)), *(u32 *)&e);
        }
    }
    func_ov002_02244fe4(15, *(u32 *)&e);
}
