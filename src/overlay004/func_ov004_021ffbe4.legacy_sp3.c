typedef unsigned short u16;
typedef unsigned char u8;

struct State021ffbe4 {
    char pad_00[0x28];
    u16 x;
    u16 y;
    char pad_2c[0xc];
    u8 flag0 : 1;
    u8 flag1 : 1;
    u8 flag2 : 1;
};

struct Rect021ffbe4 {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
};

extern struct State021ffbe4 *data_ov004_02293c94;

int func_ov004_021ffbe4(struct Rect021ffbe4 *rect) {
    struct State021ffbe4 *s = data_ov004_02293c94;
    if (!s->flag2) {
        return 0;
    }
    if (rect->left > s->x) {
        return 0;
    }
    if (rect->right < s->x) {
        return 0;
    }
    if (rect->top > s->y) {
        return 0;
    }
    return rect->bottom >= s->y ? 1 : 0;
}
