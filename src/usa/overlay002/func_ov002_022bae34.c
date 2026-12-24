typedef struct { unsigned short index:1; unsigned short type:5; unsigned short sub:8; unsigned short rest:2; } Selection;
typedef struct { unsigned short pad[5]; unsigned short value:15; unsigned short flag:1; } Entry;
typedef struct { int active; int id; } Pair;
extern char data_ov002_022d1330[];
extern Pair data_ov002_022d281c[];
extern void *func_ov002_022a61e8(char *base, int idx, int type, int sub);
extern int func_ov002_022bda78(Pair *array, int id, int flags, void *position, int arg);
extern int Sound_PlayEffect(int a0, int r1, int r2, int r3);
static inline int contains(int i) {
    int *p = (int *)data_ov002_022d281c;
    for (; i < 16; i++, p += 2) {
        if (p[0] && p[1] == 0x1c) return 1;
    }
    return 0;
}
int func_ov002_022bae34(char *self) {
    switch (*(int *)(self + 0xc60)) {
    case 0: {
        Selection selection = *(Selection *)(self + 0xc68);
        Entry *entry = func_ov002_022a61e8(data_ov002_022d1330, selection.index, selection.type, selection.sub);
        func_ov002_022bda78(data_ov002_022d281c, 0x1c, entry->flag, self + 0xc80, 0);
        Sound_PlayEffect(0x92, -1, 0, 1);
        *(int *)(self + 0xc60) = 1;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 1: {
        if (contains(0)) break;
        *(int *)(self + 0xc60) = 2;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 2:
        *(int *)(self + 0xcc8) = 0xc;
        *(int *)(self + 0xc54) = 0;
        return 0;
    }
    *(int *)(self + 0xc64) += 1;
    return 1;
}







