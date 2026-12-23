typedef struct { unsigned short x, y; unsigned char w, h; } Rect;
typedef struct { unsigned short f0, f2, f4, f6, f8, fa; } Box;
extern int func_ov017_021b2be4(Rect *r);
extern void func_ov017_021b3f90(int a1, int a2, int a3, Box *src, int dx, int dy);
extern void func_ov017_021b40fc(int a0, int x, int flags);
extern int func_ov017_021b7cac(void *p);
extern int func_ov017_021b4cf8(void *p);
extern char data_ov017_021b899c[];
extern char data_ov017_021b7fc8[], data_ov017_021b7fa0[], data_ov017_021b7faa[];
extern char data_ov017_021b7fb4[], data_ov017_021b7fbe[], data_ov017_021b8510[];
extern unsigned char data_ov017_021b8794[];
extern char data_02104e6c[];
int func_ov017_021b302c(int *p) {
    int state;
    char *box;
    if (*(int *)(data_ov017_021b899c + 8) != 0)
        func_ov017_021b7cac(data_ov017_021b899c);
    box = data_ov017_021b7fc8;
    state = 0;
    if (func_ov017_021b2be4((Rect *)box) != 0) {
        if (*(int *)(data_ov017_021b899c + 8) == 0) {
            p[3] = 4;
            state = 1;
        }
    }
    func_ov017_021b3f90((int)p, 14, state, (Box *)box, -1, -1);
    switch (p[1]) {
    case 0:
        box = data_ov017_021b7fa0;
        state = 0;
        if (func_ov017_021b2be4((Rect *)box) != 0) {
            if (*(int *)(data_ov017_021b899c + 8) == 0) {
                p[3] = 0;
                state = 1;
            }
        }
        func_ov017_021b3f90((int)p, 15, state, (Box *)box, -1, -1);
        state = 1;
        box = data_ov017_021b7faa;
        if (data_ov017_021b8794[0x1ce] == 6 || data_ov017_021b8794[0x1ce] == 11) {
            state = 0;
        } else if (func_ov017_021b2be4((Rect *)box) != 0) {
            if (*(int *)(data_ov017_021b899c + 8) == 0) {
                p[3] = 1;
                state = 2;
            }
        }
        func_ov017_021b3f90((int)p, 16, state, (Box *)box, -1, -1);
        box = data_ov017_021b7fb4;
        if (((*(unsigned int *)(data_02104e6c + 0xa64) & 0x1f00000) >> 20) != 0 || *(int *)(data_02104e6c + 0xa74) != 0) {
            state = 0;
            if (func_ov017_021b2be4((Rect *)box) != 0) {
                if (*(int *)(data_ov017_021b899c + 8) == 0) {
                    p[3] = 2;
                    state = 1;
                }
            }
            func_ov017_021b3f90((int)p, 17, state, (Box *)box, -1, -1);
        } else {
            func_ov017_021b3f90((int)p, 27, state, (Box *)box, -1, -1);
        }
        box = data_ov017_021b7fbe;
        state = 0;
        if (func_ov017_021b2be4((Rect *)box) != 0) {
            if (*(int *)(data_ov017_021b899c + 8) == 0) {
                p[3] = 3;
                state = 1;
            }
        }
        func_ov017_021b3f90((int)p, 18, state, (Box *)box, -1, -1);
        if (*(int *)(data_ov017_021b899c + 8) == 0)
            func_ov017_021b3f90((int)p, 11, -1, (Box *)(data_ov017_021b7fa0 + p[3] * 10), -1, -1);
        break;
    case 1:
        if (p[2] == 0) func_ov017_021b4cf8(data_ov017_021b8510);
        break;
    }
    func_ov017_021b40fc((int)p, 248, 148);
    return 1;
}
