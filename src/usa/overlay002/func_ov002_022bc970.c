typedef struct { int active; int id; } Pair;
extern Pair data_ov002_022d281c[];
extern int data_ov002_022d1a18[];
extern int data_ov002_022d0e4c[];
extern int data_ov002_022ccb54[];
extern char data_ov002_022ccee4[];
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_02037d70(int modeArg, void *arg1, void *arg2);
extern int func_020a9698(char *dest, const char *format, ...);
extern int func_ov002_022bda78(Pair *array, int id, int flags, void *position, int arg);
static inline int contains(int i, Pair *p) {
    for (; i < 16; i++, p++) {
        if (p->active && p->id == 0x15) return 1;
    }
    return 0;
}
int func_ov002_022bc970(char *self) {
    switch (*(int *)(self + 0xc60)) {
    case 0:
        data_ov002_022d1a18[1] = 0;
        *(int *)(self + 0xc60) = 1;
        *(int *)(self + 0xc64) = 0;
        break;
    case 1:
        if (*(int *)(self + 0xc64) == 8) func_02037d70(data_ov002_022d0e4c[0x36], 0, 30);
        if (*(int *)(self + 0xc64) == 0x27) func_020371b8(0x2d, -1, 0, 1);
        if (*(int *)(self + 0xc64) >= 0x2d) {
            int i;
            char *dest;
            func_ov002_022bda78(data_ov002_022d281c, 0x15, 0, 0, 0);
            dest = self + 0x924;
            for (i = 0; i < 5; i++, dest += 0x28) {
                func_020a9698(dest, data_ov002_022ccee4, data_ov002_022ccb54[i]);
            }
            *(int *)(self + 0xc60) = 2;
            *(int *)(self + 0xc64) = 0;
        }
        break;
    case 2: {
        Pair *p = data_ov002_022d281c;
        if (*(int *)(self + 0xc64) == 0x37 || *(int *)(self + 0xc64) == 0x46 || *(int *)(self + 0xc64) == 0x55 || *(int *)(self + 0xc64) == 0x64 || *(int *)(self + 0xc64) == 0x73) func_020371b8(0x52, -1, 0, 1);
        if (*(int *)(self + 0xc64) == 0xbe) func_020371b8(0x50, -1, 0, 1);
        if (contains(0, p)) break;
        func_ov002_022bda78(p, 0x16, 0, 0, 0);
        *(int *)(self + 0xc60) = 3;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 3:
        if (*(int *)(self + 0xc64) == 0xe1) func_020371b8(0x51, -1, 0, 1);
        if (*(int *)(self + 0xc64) >= 0x12c) {
            *(int *)(self + 0xc60) = 4;
            *(int *)(self + 0xc64) = 0;
        }
        break;
    case 4:
        if (*(int *)(self + 0xc64) >= 0xf) {
            *(int *)(self + 0xc60) = 5;
            *(int *)(self + 0xc64) = 0;
        }
        break;
    case 5:
        data_ov002_022d1a18[1] = 1;
        *(int *)(self + 0xcc8) = 0xc;
        *(int *)(self + 0xc54) = 0;
        return 0;
    }
    *(int *)(self + 0xc64) += 1;
    return 1;
}


