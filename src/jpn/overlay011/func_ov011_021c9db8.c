extern char *GetSystemWork(void);
/* The existing forwarder is typed void, but this caller consumes r0. */
extern int func_02013980(void);
extern int func_ov011_021cf218(void);
extern void func_ov011_021c9da0(void);
/* This caller passes r0 through the argument-free dispatch wrapper. */
extern void func_ov011_021c9dac(int);
extern void func_ov000_021b1824(int);
extern char data_ov000_021c74b4[];
struct Flags { unsigned pad:9; unsigned mode:2; unsigned rest:21; };
struct Card { unsigned pad:13; unsigned id:8; unsigned rest:11; };
void func_ov011_021c9db8(int state) {
    if (((struct Flags *)(GetSystemWork() + 0x900))->mode & 2) {
        struct Flags *f = (struct Flags *)(GetSystemWork() + 0x900);
        f->mode &= ~2;
        return;
    }
    if (state == 0) {
        func_ov000_021b1824(0);
        func_ov011_021c9da0();
        return;
    }
    if (!func_ov011_021cf218()) return;
    switch (state) {
    case 1: {
        int id = ((struct Card *)(data_ov000_021c74b4 + 0x24))->id;
        if (func_02013980() == 0 && (id == 0x32 || id == 0x44)) {
            func_ov000_021b1824(1);
        } else if (func_02013980() == 2 && (unsigned)(id - 0x21) <= 1) {
            func_ov000_021b1824(2);
        } else {
            func_ov000_021b1824(0);
        }
        switch (id) {
        case 0x15: case 0x20: case 0x30: case 0x32: case 0x44:
            func_ov011_021c9dac(0xb0); return;
        case 0x2f:
            func_ov011_021c9dac(0xa0); return;
        case 0x2b:
            func_ov011_021c9dac(0xcc); return;
        case 0x22:
            if (func_02013980() == 0) {
                func_ov011_021c9dac(0xcb); return;
            }
            func_ov011_021c9da0(); return;
        default:
            func_ov011_021c9da0(); return;
        }
    }
    case 0:
        func_ov000_021b1824(0);
        func_ov011_021c9da0(); return;
    }
}

