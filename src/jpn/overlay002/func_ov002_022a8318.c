typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 side : 1;
    u16 kind : 5;
    u16 idx : 8;
    u16 pad : 2;
} Bits;

extern int func_ov002_022591b4(void *self);
extern int func_ov002_022ae5dc(void *p);
extern u32 data_ov002_022cd65c[];
extern u16 data_ov002_022d19bc;

int func_ov002_022a8318(char *self) {
    int r = func_ov002_022591b4(self);
    Bits *b;
    switch (r) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        return 0;
    }
    b = (Bits *)(self + 0x590);
    if (b->kind <= 10) {
        return (*(u32 *)(self + b->side * 4 + 0x588) >> b->kind) & 1;
    }
    if (b->kind == 11) {
        return (*(u32 *)(self + b->side * 4 + 0x588) >>
                (b->idx - *(int *)(self + b->side * 0xcc + 0x488) + 0x10)) & 1;
    }
    if (data_ov002_022cd65c[1] != b->side || b->kind != 13) {
        return 0;
    }
    return func_ov002_022ae5dc(&data_ov002_022d19bc);
}
