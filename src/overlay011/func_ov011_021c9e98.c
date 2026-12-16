extern char *GetSystemWork(void);
/* The existing forwarder is typed void, but this caller consumes r0. */
extern int func_020139b4(void);
extern int func_ov011_021cf2dc(void);
extern void func_ov011_021c9e80(void);
/* This caller passes r0 through the argument-free dispatch wrapper. */
extern void func_ov011_021c9e8c(int);
extern void func_ov000_021b1910(int);
extern char data_ov000_021c7594[];
struct Flags { unsigned pad:9; unsigned mode:2; unsigned rest:21; };
struct Card { unsigned pad:13; unsigned id:8; unsigned rest:11; };
void func_ov011_021c9e98(int state) {
    if (((struct Flags *)(GetSystemWork() + 0x900))->mode & 2) {
        struct Flags *f = (struct Flags *)(GetSystemWork() + 0x900);
        f->mode &= ~2;
        return;
    }
    if (state == 0) {
        func_ov000_021b1910(0);
        func_ov011_021c9e80();
        return;
    }
    if (!func_ov011_021cf2dc()) return;
    switch (state) {
    case 1: {
        int id = ((struct Card *)(data_ov000_021c7594 + 0x24))->id;
        if (func_020139b4() == 0 && (id == 0x32 || id == 0x44)) {
            func_ov000_021b1910(1);
        } else if (func_020139b4() == 2 && (unsigned)(id - 0x21) <= 1) {
            func_ov000_021b1910(2);
        } else {
            func_ov000_021b1910(0);
        }
        switch (id) {
        case 0x15: case 0x20: case 0x30: case 0x32: case 0x44:
            func_ov011_021c9e8c(0xb0); return;
        case 0x2f:
            func_ov011_021c9e8c(0xa0); return;
        case 0x2b:
            func_ov011_021c9e8c(0xcc); return;
        case 0x22:
            if (func_020139b4() == 0) {
                func_ov011_021c9e8c(0xcb); return;
            }
            func_ov011_021c9e80(); return;
        default:
            func_ov011_021c9e80(); return;
        }
    }
    case 0:
        func_ov000_021b1910(0);
        func_ov011_021c9e80(); return;
    }
}

