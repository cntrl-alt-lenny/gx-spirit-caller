struct Global { char pad[0x5a8]; int state; int count; };
struct Mode { char pad[0xcec]; int side; };
struct Count { int value; char pad[0x864]; };
struct Record { unsigned int card:13; unsigned int bit:1; unsigned int pad:8; unsigned int value:8; unsigned int top:2; };
struct Side { char pad[0x5d0]; struct Record records[166]; };
extern struct Global data_ov002_022ce1a8;
extern struct Mode data_ov002_022d008c;
extern struct Count data_ov002_022cf0a8[];
extern char data_ov002_022cf08c[];
extern int func_ov002_021d8114(unsigned int arg0, unsigned int arg1);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
int func_ov002_02236acc(void) {
    int side = data_ov002_022d008c.side ^ data_ov002_022ce1a8.count;
    struct Record *r;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        data_ov002_022ce1a8.count = 0;
        func_ov002_021e2a4c(0);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf0a8[side & 1].value == 0) return 0x7d;
    case 0x7e:
        if (data_ov002_022cf0a8[side & 1].value != 0) {
            r = &((struct Side *)(data_ov002_022cf08c + (side & 1) * 0x868))->records[data_ov002_022cf0a8[side & 1].value - 1];
            func_ov002_021d8114(side, r->value * 2 + r->bit);
            return 0x7e;
        }
        func_ov002_021e277c(side);
        return 0x7d;
    case 0x7d:
        if (++data_ov002_022ce1a8.count < 2) return 0x7f;
        func_ov002_021e2b6c(data_ov002_022ce1a8.count);
        return 0;
    }
    return 0;
}

