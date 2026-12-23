typedef struct {
    char pad_00[0x28];
    unsigned short x;
    unsigned short y;
    char pad_2c[0x38 - 0x2c];
    unsigned char touched : 1;
} Unk02293c94;

typedef struct {
    unsigned short left;
    unsigned short top;
    unsigned short right;
    unsigned short bottom;
} Rect021ffcbc;

extern Unk02293c94 *data_ov004_02293c94;

int func_ov004_021ffcbc(Rect021ffcbc *rect) {
    Unk02293c94 *p = data_ov004_02293c94;
    if (!p->touched) {
        return 0;
    }
    if (rect->left > p->x) {
        return 0;
    }
    if (rect->right < p->x) {
        return 0;
    }
    if (rect->top > p->y) {
        return 0;
    }
    return rect->bottom >= p->y ? 1 : 0;
}
