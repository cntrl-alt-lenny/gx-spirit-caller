typedef struct { int obj; int idx; } Slot_ov002_022bdb88;
typedef struct { unsigned int id : 13; unsigned int rest : 19; } Card;
extern Slot_ov002_022bdb88 data_ov002_022d281c[];
extern int data_ov002_022d1a18[];
extern char data_ov002_022ccee4[];
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern int func_020a9698(char *dest, const char *format, ...);
extern void *func_ov002_021afab0(int i);
extern int func_ov002_022bda78(Slot_ov002_022bdb88 *slots, int idx, unsigned int pos, int *v1, int *v2);
static inline int contains(int i, Slot_ov002_022bdb88 *p) {
    for (; i < 16; i++, p++) {
        if (p->obj && p->idx == 0x37) return 1;
    }
    return 0;
}
static inline int cardCount(char *self) {
    return *(int *)(self + 0xc58);
}
int func_ov002_022bc688(char *self) {

    switch (*(int *)(self + 0xc60)) {
    case 0:
        data_ov002_022d1a18[1] = 0;
        *(int *)(self + 0xcfc) = *(int *)(self + 0xc58) > 5;
        *(int *)(self + 0xc60) = 1;
        *(int *)(self + 0xc64) = 0;
        break;
    case 1: {
        int i, offset, count, flags;
        if (*(int *)(self + 0xc64) < 45) break;
        flags = *(int *)(self + 0xc58);
        if (*(int *)(self + 0xcfc)) flags |= 0x100;
        else if (flags > 5) flags = 5;
        func_ov002_022bda78(data_ov002_022d281c, 0x37, flags, 0, 0);
        count = *(int *)(self + 0xc58);
        if (*(int *)(self + 0xcfc)) {
            if (count >= 3) count = 3;
        }
        func_020a9698(self + 0x924, data_ov002_022ccee4, *(int *)(self + 0xc5c));
        i = 0;
        if (i < count) {
            offset = 0;
            do {
                int id = ((Card *)func_ov002_021afab0(i))->id;
                func_020a9698(self + 0x924 + (offset + 0x28), data_ov002_022ccee4, id);
                i++;
                offset += 0x28;
            } while (i < count);
        }
        *(int *)(self + 0xc60) = 2;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 2: {
        int i;
        Slot_ov002_022bdb88 *p = data_ov002_022d281c;
        int count = cardCount(self);
        int delay;
        if (*(int *)(self + 0xcfc)) delay = count * 20 + 60;
        else delay = count == 0 ? 75 : 105;
        if (*(int *)(self + 0xc64) == 5) func_020371b8(0x3d, -1, 0, 1);
        else if (*(int *)(self + 0xc64) == delay) func_020371b8(0x3e, -1, 0, 1);
        if (*(int *)(self + 0xcfc) && count > 3) {
            int frame = *(int *)(self + 0xc64);
            i = frame / 20;
            if (frame % 20 == 0 && i >= 3 && i < count) {
                int id = ((Card *)func_ov002_021afab0(i))->id;
                func_020a9698(self + 0x924 + (i % 3 + 1) * 0x28, data_ov002_022ccee4, id);
            }
        }
        if (contains(0, p)) break;
        *(int *)(self + 0xc60) = 3;
        *(int *)(self + 0xc64) = 0;
        break;
    }
    case 3:
        if (*(int *)(self + 0xc64) < 15) break;
        *(int *)(self + 0xc60) = 4;
        *(int *)(self + 0xc64) = 0;
        break;
    case 4:
        data_ov002_022d1a18[1] = 1;
        *(int *)(self + 0xcc8) = 12;
        *(int *)(self + 0xc54) = 0;
        return 0;
    }
    *(int *)(self + 0xc64) += 1;
    return 1;
}
