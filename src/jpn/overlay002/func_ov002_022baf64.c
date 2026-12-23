typedef struct { unsigned short index:1; unsigned short type:5; unsigned short sub:8; unsigned short rest:2; } Selection;
typedef struct { int active; int id; } Pair;
extern Pair data_ov002_022d281c[];
extern char data_ov002_022ccee4[];
extern char data_ov002_022ccef8[];
extern int data_ov002_022d1a18[];
extern int func_0202de48(int unused0);
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_020a9698(char *dst, const char *fmt, ...);
extern int func_ov002_022bda78(Pair *array, int id, int flags, void *position, int arg);
static inline int map_kind(int value) {
    if (value == 8) return 0;
    if (value == 7) return 1;
    if (value == 3) return 3;
    if (value == 2) return 4;
    return 2;
}
static inline int contains(Pair *p, int flag) {
    int i;
    for (i = 0; i < 16; i++, p++) {
        if (p->active && p->id == (flag ? 0x30 : 0x31)) return 1;
    }
    return 0;
}
int func_ov002_022baf64(char *self) {
    switch (*(int *)(self + 0xc60)) {
    case 0: {
        Selection selection = *(Selection *)(self + 0xc68);
        Pair *array = data_ov002_022d281c;
        int flag = selection.type < 16 ? 1 : 0;
        int kind;
        int extra;
        kind = map_kind(func_0202de48(*(int *)(self + 0xc5c)));
        extra = selection.type == 14 ? 0x100 : 0;
        extra |= kind;
        func_ov002_022bda78(array, flag ? 0x30 : 0x31, extra, self + 0xc80, 0);
        func_020a9698(self + 0x924, data_ov002_022ccee4, *(int *)(self + 0xc5c));
        func_020a9698(self + 0x94c, data_ov002_022ccef8);
        if (flag) func_020371b8(0x41, -1, 0, 1);
        data_ov002_022d1a18[1] = 0;
        *(int *)(self + 0xcf0) = flag ? 0 : 1;
        *(int *)(self + 0xc60) = 1;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 1: {
        Selection selection = *(Selection *)(self + 0xc68);
        Pair *array = data_ov002_022d281c;
        int flag = selection.type < 16 ? 1 : 0;
        if (!flag && *(int *)(self + 0xc64) == 0x2d) func_020371b8(0x41, -1, 0, 1);
        if (contains(array, flag)) break;
        *(int *)(self + 0xc60) = 2;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 2:
        data_ov002_022d1a18[1] = 1;
        *(int *)(self + 0xcf0) = 0;
        *(int *)(self + 0xcc8) = 0xc;
        *(int *)(self + 0xc54) = 0;
        return 0;
    }
    *(int *)(self + 0xc64) += 1;
    return 1;
}




