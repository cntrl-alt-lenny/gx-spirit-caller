struct Ov000State {
    char pad0[0xf74];
    unsigned : 21;
    unsigned mask : 2;
    unsigned : 9;
};

struct Ov000Pair {
    char pad0[0x98];
    unsigned : 25;
    unsigned flag : 1;
    unsigned : 6;
    unsigned field9c;
};

extern struct Ov000State data_ov000_021c8c8c;
extern struct Ov000Pair data_ov000_021c9c18[];
extern unsigned func_ov000_021af3b8(void);
extern void func_ov000_021acaf8(struct Ov000Pair *p);
extern void func_ov000_021acc58(struct Ov000Pair *p);

void func_ov000_021b23b0(void) {
    struct Ov000Pair *p;
    unsigned i;
    int mask = data_ov000_021c8c8c.mask;

    for (p = data_ov000_021c9c18, i = 0; i < 2; i++, p++) {
        if (mask & 1) {
            if (func_ov000_021af3b8())
                p->flag = 1;
            else
                p->flag = 0;
        }
        mask >>= 1;
        func_ov000_021acaf8(p);
        func_ov000_021acc58(p);
    }
}
