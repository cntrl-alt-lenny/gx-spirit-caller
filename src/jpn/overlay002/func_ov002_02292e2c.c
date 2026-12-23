typedef struct { unsigned short pad; unsigned short side : 1; } Self;
typedef struct { unsigned int id:13; unsigned int bit:1; unsigned int pad:8; unsigned int index:8; unsigned int rest:2; } Entry;
extern char data_ov002_022cf1a8[];
extern char data_ov002_022cf098[];
extern char data_ov002_022cf08c[];
extern int func_0202e1e0(int x);
extern int func_02030538(int a);
extern int func_ov002_021bc538(int arg0);
extern int func_ov002_021c37e4(int side, int index);
int func_ov002_02292e2c(Self *self) {
    unsigned int i;
    if (!((*(unsigned int *)(data_ov002_022cf1a8 + (self->side & 1) * 0x868) >> 17) & 1)) {
        if (func_ov002_021bc538(self->side) != 0) {
            i = 0;
            if (i < *(unsigned int *)(data_ov002_022cf098 + (self->side & 1) * 0x868)) do {
                unsigned int id = ((Entry *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x120))[i].id;
                if (func_0202e1e0(id) != 0 && func_02030538(id) == 0) {
                    Entry *p = &((Entry *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + 0x120))[i];
                    if (func_ov002_021c37e4(self->side, p->index * 2 + p->bit) >= 7) return 1;
                }
                i++;
            } while (i < *(unsigned int *)(data_ov002_022cf08c + (self->side & 1) * 0x868 + 0xc));
        }
    }
    return 0;
}


