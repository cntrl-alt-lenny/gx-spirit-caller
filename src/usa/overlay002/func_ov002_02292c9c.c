typedef struct { unsigned short pad; unsigned short side : 1; } Self;
typedef struct { unsigned int id:13; unsigned int bit:1; unsigned int pad:8; unsigned int index:8; unsigned int rest:2; } Entry;
extern char data_ov002_022cf1a8[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf08c[];
extern int func_0202e1e0(int x);
extern int func_02030538(int a);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_02292c94(void);
extern int func_ov002_0228d434(int side, int (*predicate)(void), int flag, int mode);
extern int func_ov002_021c37e4(int side, int index);
/* The caller supplies a side and tests the result; the existing void/pointer definition loses both facts. */
extern int func_ov002_0227d570(int side, int arg);
int func_ov002_02292c9c(Self *self) {
    int excluded;
    int i;

        if (!((*(unsigned int *)(data_ov002_022cf1a8 + (self->side & 1) * 0x868) >> 17) & 1)) {
            excluded = func_ov002_0228d434(self->side, func_ov002_02292c94, 1, 1);
            if (excluded < 0) return 0;
            i = 0;
            if (i < *(unsigned int *)(data_ov002_022cf098 + (self->side & 1) * 0x868)) do {
                int id = ((Entry *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x120))[i].id;
                if (i != excluded && func_0202e1e0(id) != 0 && func_02030538(id) == 0 && func_ov002_021bc538(self->side) != 0) {
                    Entry *p = &((Entry *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x120))[i];
                    int n = func_ov002_021c37e4(self->side, p->index * 2 + p->bit);
                    if (n >= 7) {
                        if (func_ov002_0227d570(self->side, 1) >= 0) return 1;
                    } else if (n >= 5) return 1;
                }
                i++;
            } while (i < *(unsigned int *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + 0xc));
        }
    return 0;
}






