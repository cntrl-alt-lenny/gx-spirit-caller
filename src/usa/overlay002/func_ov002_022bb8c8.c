typedef struct { int active; int id; } Pair;
extern Pair data_ov002_022d281c[];
extern char data_ov002_022ccee4[];
extern char data_ov002_022ccef8[];
extern int data_ov002_022d1a18[];
extern int func_ov002_022bda78(Pair *array, int id, int flags, void *position, int arg);
extern int func_020a9698(char *dest, const char *format, ...);
extern int func_020371b8(int a0, int r1, int r2, int r3);
static inline int contains(Pair *p, int i) {
    for (; i < 16; i++, p++) {
        if (p->active && p->id == 0x33) return 1;
    }
    return 0;
}
int func_ov002_022bb8c8(char *self) {
    switch (*(int *)(self + 0xc60)) {
    case 0:
        func_ov002_022bda78(data_ov002_022d281c, 0x33, 0, self + 0xc80, 0);
        func_020a9698(self + 0x924, data_ov002_022ccee4, *(int *)(self + 0xc5c));
        func_020a9698(self + 0x94c, data_ov002_022ccef8);
        data_ov002_022d1a18[1] = 0;
        *(int *)(self + 0xc60) = 1;
        *(int *)(self + 0xc64) = 0;
        break;
    case 1: {
        Pair *p = data_ov002_022d281c;
        if (*(int *)(self + 0xc64) == 15)
            func_020371b8(0x34, -1, 0, 1);
        if (contains(p, 0)) break;
        *(int *)(self + 0xc60) = 2;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 2:
        data_ov002_022d1a18[1] = 1;
        *(int *)(self + 0xcc8) = 0xc;
        *(int *)(self + 0xcd0) = 3;
        *(int *)(self + 0xc54) = 0;
        return 0;
    }
    *(int *)(self + 0xc64) += 1;
    return 1;
}

