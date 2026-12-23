extern char data_ov012_021cc6dc[];
struct Input { char pad[0x54]; unsigned short keys; };
extern struct Input data_02104bac;
struct Table6 { int w[6]; };
struct Table40 { int w[5][8]; };
extern struct Table6 data_ov012_021cc0f0;
extern struct Table40 data_ov012_021cc1e8;
extern unsigned int func_02006194(void);
extern void *func_ov012_021caf44(void);
extern void func_02006110(int *, int *);
extern int func_ov012_021ca36c(int, int);
extern void func_ov000_021ab4ec(int, int);
extern int func_02006c0c(int, int, int);
extern int func_ov000_021b142c(void);
extern char *func_0202c0c0(int id);
extern void func_ov000_021add44(char *, int);
/* The original consumes r0 from this forwarding function. */
extern int func_020139b4(void);
extern void func_ov000_021af560(int, int, int);
extern void func_ov012_021ca3fc(int);
struct Nibbles { unsigned a:4, b:4, rest:24; };
struct Flags { unsigned selection:8, pad:8, mode:2, rest:14; };
void func_ov012_021ca450(void) {
    char *d = data_ov012_021cc6dc;
    int sel;
    int x, y;
    if ((func_02006194() && !func_ov012_021caf44()) ||
        (data_02104bac.keys & 0xf0) ||
        ((struct Flags *)(d + 0x16c))->mode) {
        func_02006110(&x, &y);
        x = (*(int *)(d + 0x148) >> 12) + x;
        y = (*(int *)(d + 0x14c) >> 12) + y;
        if ((data_02104bac.keys & 0xf0) ||
            ((struct Flags *)(d + 0x16c))->mode) {
            sel = ((struct Nibbles *)(d + 0x160))->a;
        } else {
            sel = func_ov012_021ca36c(x, y);
            switch (*(int *)(d + 0x15c)) {
            case 0: ((struct Nibbles *)(d + 0x160))->a = sel; break;
            case 1: ((struct Nibbles *)(d + 0x160))->b = sel; break;
            }
        }
        if (((struct Flags *)(d + 0x16c))->selection != sel) {
            struct Table6 a = data_ov012_021cc0f0;
            struct Table40 b = data_ov012_021cc1e8;
            ((struct Flags *)(d + 0x16c))->selection = sel;
            func_ov000_021ab4ec(0, 1);
            *(unsigned *)(d + 0x160) &= 0xff0000ff;
            if (sel != 0) {
                switch (*(int *)(d + 0x15c)) {
                case 0:
                    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & 0x43) | 0x3f84;
                    *(int *)(d + 0x184) = func_02006c0c(a.w[sel-1], 4, 0);
                    break;
                case 1:
                    *(volatile unsigned short *)0x04000008 = (*(volatile unsigned short *)0x04000008 & 0x43) | 0xe004;
                    *(int *)(d + 0x184) = func_02006c0c((b.w - 1)[((struct Nibbles *)(d + 0x160))->a][sel-1], 4, 0);
                    break;
                }
                if (func_ov000_021b142c())
                    func_ov000_021add44(func_0202c0c0(((struct Nibbles *)(d + 0x160))->a + 0x516), 0);
            }
            if (((struct Flags *)(d + 0x16c))->mode == 2)
                func_ov000_021af560(sel, 0x10, func_020139b4());
            else
                func_ov012_021ca3fc(0);
        }
    }
    ((struct Flags *)(d + 0x16c))->mode = 0;
}






