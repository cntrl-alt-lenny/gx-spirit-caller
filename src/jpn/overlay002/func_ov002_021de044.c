typedef unsigned int u32;
struct Arg { unsigned short value; unsigned short side:1; unsigned short pad:13; unsigned short flip:1; unsigned short last:1; };
struct State { char pad[0xd4]; u32 mask; int flags; char pad2[0xc10]; int side; };
struct Slot { unsigned int id:13; unsigned int rest:19; char pad[16]; };
extern struct State data_ov002_022d008c;
extern char data_ov002_022cf08c[];
extern unsigned int func_ov002_021dbe24(int a, unsigned int mask, int b, int c);
extern int func_ov002_021b2fcc(int a, int b, int c);
extern int func_ov002_021b3dec(int a, int b, int c);
extern void func_ov002_021dbea8(int a, int b, int c, int d, int e);
extern void func_ov002_021dd860(int a, int b, int c, int d, int e);
extern int func_0202e274(int unused0);
extern int func_ov002_021fe2e4(void);
/* These callees have unused formal arguments; the original supplies none. */
extern int func_ov002_021ca43c();
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
u32 func_ov002_021de044(struct Arg *arg, u32 mask, int kind, int flags)
{
    int i, side, j;
    u32 selected, excluded;
    int bit;
    u32 saved;
    int base;
    int position;
    struct Slot *slot;
    int player, index;
    saved = data_ov002_022d008c.mask;
    selected = func_ov002_021dbe24((int)arg, mask, kind, (flags & 2) != 0);
    excluded = 0;

    if (flags & 2) {
        for (i = 0; i < 2; i++) {
            side = data_ov002_022d008c.side ^ i;
            base = side << 4;
            for (j = 0, bit = base; j <= 4; bit++, j++) {
                if (selected & (1 << bit)) {
                    if (func_ov002_021b2fcc(side, j, 0x1825) != 0)
                        excluded |= 1 << bit;
                }
            }
            if (arg->value != 0) {
                for (bit = 5, j = base + 5; bit <= 10; j++, bit++) {
                    if (selected & (1 << j)) {
                        if (func_ov002_021b3dec(side, bit, 0x1513) != 0)
                            excluded |= 1 << j;
                    }
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        j = data_ov002_022d008c.side ^ i;
        for (bit = 0, side = j << 4; bit <= 10; side++, bit++) {
            if (selected & (1 << side))
                func_ov002_021dbea8(j, bit, flags, arg->value, j != arg->side);
        }
    }
    if (data_ov002_022d008c.mask != 0) {
        func_ov002_021fe2e4();
        data_ov002_022d008c.flags = func_ov002_021ca43c();
        func_ov002_021e2a4c();
        data_ov002_022d008c.mask = saved | (selected ^ excluded);
        for (i = 0; i < 2; i++) {
            char *row;
            player = data_ov002_022d008c.side ^ i;
            row = data_ov002_022cf08c + (player & 1) * 0x868;
            position = player << 4;
            slot = (struct Slot *)(row + 0x30);
            for (index = 0; index <= 10; position++, slot++, index++) {
                if (selected & (1 << position)) {
                    int code;
                    if (func_0202e274(slot->id) != 0 && (kind == 11 || kind == 13))
                        code = 12;
                    else
                        code = kind;
                    data_ov002_022d008c.mask &= ~(1 << position);
                    func_ov002_021dd860(player, index, code, flags + (player != (arg->side ^ arg->flip)) + 0x10000, arg->value);
                }
            }
        }
        func_ov002_021e2b6c();
    }
    return data_ov002_022d008c.mask ^ saved;
}






