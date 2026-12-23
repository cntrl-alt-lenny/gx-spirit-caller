typedef unsigned int u32;
typedef unsigned short u16;
struct SlotId { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 top:2; };
struct Arg { u16 value; u16 side:1; u16 pad:13; u16 flip:1; u16 last:1; };
struct Ov002Self;
struct State { char pad[0x494]; u32 head; u16 entries[128]; char gap[0x10]; int phase; char gap2[0xf0]; int key, param; u32 max; int total; u32 used; int flag; int slots[5]; };
struct Select { char pad[0xd70]; int player; u32 kind; int index; };
extern struct State data_ov002_022ce288;
extern struct Select data_ov002_022d016c;
extern int data_ov002_022cd744[];
extern struct SlotId data_ov002_022cdc88[];
struct Player { char pad0[0x120]; struct SlotId hand[80]; char pad260[0x140]; struct SlotId field[30]; struct SlotId grave[80]; char pad558[0x310]; };
extern struct Player data_ov002_022cf16c[];
extern int func_0202b8f0(int);
extern int func_02031684(int);
extern void func_ov002_021ae400(int,int);
extern void func_ov002_021af9d0(int,int,int,int);
extern int *func_ov002_021afb74(void);
extern u32 func_ov002_021b947c(int);
extern int func_ov002_021b9830(int);
extern int func_ov002_021b993c(int,int);
extern int func_ov002_021b9aa8(u32,u32);
extern struct SlotId *func_ov002_021b9b64(int);
extern int func_ov002_021b9ecc(int,int);
extern int func_ov002_021c848c(int,int);
extern void *func_ov002_021c93f0(int,int,int);
extern int func_ov002_021c9504(int,int,int);
extern int func_ov002_021ca5bc(int);
extern void func_ov002_021d479c(u16,u16,u16,u16);
extern void func_ov002_021d7b44(int,struct SlotId *,int);
/* The wrapper's own definition types all three as void *; r0 and r2 carry the integer side and flags. */
extern void func_ov002_021d7c1c(int,void *,int);
extern int func_ov002_021d8184(int,void *,int);
extern u32 func_ov002_021de134(struct Arg *,u32,int,int);
extern int func_ov002_021de8fc(int,int,int);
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
extern int func_ov002_022593f4(void);
extern int func_ov002_0227adb8(int,void *,int,int);
extern int func_ov002_0229ade0(int,int,int,int);
extern void func_ov002_0229cf10(char *,const char *,int);

static inline int pack(u16 hi, u16 lo) { return lo | (hi << 16); }

/* Location of a ring entry, or 0 when its position is already held by a slot. */
static inline u32 locate(int packed)
{
    int i;
    u32 loc = func_ov002_021b947c(packed);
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
    struct SlotId *p;

    switch (data_ov002_022ce288.phase) {
    case 0x80:
        if (!func_ov002_0223bdb8((struct Ov002Self *)arg, arg1)) return 0;
        func_ov002_021ae400(arg->side, 0x5b);
        return 0x7f;
    case 0x7f:
        func_ov002_021af9d0(side, 6, arg->value, 0);
        return 0x7e;
    case 0x7e: {
        struct SlotId *p;
        data_ov002_022ce288.key = ((struct SlotId *)func_ov002_021afb74())->id;
        p = (struct SlotId *)func_ov002_021afb74();
        data_ov002_022ce288.param = ((struct SlotId *)func_ov002_021afb74())->value * 2 + p->bit;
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
        if (func_ov002_022593f4()) {
            int card;
            int packed;
            struct SlotId *p;
            u32 n;
            if (data_ov002_022d016c.kind <= 4) card = func_ov002_021b9ecc(data_ov002_022d016c.player, data_ov002_022d016c.kind + data_ov002_022d016c.index);
            else card = func_ov002_021c9504(data_ov002_022d016c.player, data_ov002_022d016c.kind, data_ov002_022d016c.index);
            p = func_ov002_021c93f0(data_ov002_022d016c.player, data_ov002_022d016c.kind, data_ov002_022d016c.index);
            packed = ((struct SlotId *)func_ov002_021c93f0(data_ov002_022d016c.player, data_ov002_022d016c.kind, data_ov002_022d016c.index))->value * 2 + p->bit;
            if (func_ov002_021b9aa8(side, packed) >= 0) func_ov002_0223b5cc(card, 1);
            else func_ov002_0223b6ec(side, data_ov002_022d016c.kind + data_ov002_022d016c.index, 1);
            /* The store is into the same struct, so the count is read again after it. */
            data_ov002_022ce288.entries[(data_ov002_022ce288.head + data_ov002_022ce288.used) & 127] = packed;
            n = data_ov002_022ce288.used;
            data_ov002_022cdc88[n] = *func_ov002_021b9b64(packed);
            func_ov002_0229ade0(0x2b, data_ov002_022d016c.player, data_ov002_022d016c.kind, pack(n, packed));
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
                int loc = func_ov002_021b947c(data_ov002_022ce288.entries[(data_ov002_022ce288.head + i) & 127]);
                func_ov002_021d479c((side ? 0x8000 : 0) | 0x4b, (unsigned char)((u16)loc >> 8), i, data_ov002_022ce288.entries[(data_ov002_022ce288.head + i) & 127]);
            }
            data_ov002_022ce288.total = 0;
            for (i = 0; i < 5; i++) data_ov002_022ce288.slots[i] = 0xffff;
            for (i = 0; i < (int)data_ov002_022ce288.max; i++) {
                int loc = func_ov002_021b9830(data_ov002_022ce288.entries[(data_ov002_022ce288.head + i) & 127]);
                if (loc >= 0) {
                    int slot = (unsigned char)((u16)loc >> 8);
                    data_ov002_022ce288.slots[slot] = i;
                    mask |= 1 << (slot + side * 16);
                    if (data_ov002_022ce288.key == 0x18fb) data_ov002_022ce288.total += func_ov002_021c848c(side, slot);
                }
            }
            switch (arg->value) {
            case 0x149c: case 0x1920: case 0x1921: case 0x1a7f:
                func_ov002_021de8fc((int)arg, mask, 0x20);
                break;
            default:
                func_ov002_021de134(arg, mask, 14, 0x20);
                break;
            }
        }
        while (data_ov002_022ce288.used < data_ov002_022ce288.max) {
            packed = data_ov002_022ce288.entries[(data_ov002_022ce288.head + data_ov002_022ce288.used) & 127];
            loc = locate(packed);
            kind = (u16)loc >> 8;
            if (kind == 11) {
                index = (u16)(loc >> 16);
                flags = func_ov002_021ca5bc(packed) ? 0x20 : 0x10;
                func_ov002_021d479c((side ? 0x8000 : 0) | 0x4c, 11, data_ov002_022ce288.used, packed);
                func_ov002_02254a2c(side);
                if (arg->value == 0x149c) {
                    p = &data_ov002_022cf16c[side & 1].hand[index];
                    func_ov002_021d7b44(side, p, flags);
                } else {
                    p = &data_ov002_022cf16c[side & 1].hand[index];
                    func_ov002_021d7c1c(side, p, flags);
                }
                if (data_ov002_022ce288.key == 0x18fb) data_ov002_022ce288.total += func_0202b8f0(p->id);
                data_ov002_022ce288.used++;
                return 0x64;
            } else if (kind == 14) {
                index = (u16)(loc >> 16);
                func_ov002_021d479c((side ? 0x8000 : 0) | 0x4c, 14, data_ov002_022ce288.used, packed);
                p = &data_ov002_022cf16c[side & 1].grave[index];
                func_ov002_021d8184(side, p, 0x10);
                if (data_ov002_022ce288.key == 0x18fb) data_ov002_022ce288.total += func_0202b8f0(p->id);
                data_ov002_022ce288.used++;
                return 0x64;
            } else {
                data_ov002_022ce288.used++;
            }
        }
        return 0x63;
    case 0x63:
        func_ov002_021d479c((side ? 0x8000 : 0) | 0x4d, data_ov002_022ce288.key, data_ov002_022ce288.param, data_ov002_022ce288.max);
        index = func_ov002_021b993c(side, data_ov002_022ce288.param);
        func_ov002_0227adb8(side, &data_ov002_022cf16c[side & 1].field[index], 1, (arg->value << 16) | 1);
        return 0;
    }
    return 0;
}
