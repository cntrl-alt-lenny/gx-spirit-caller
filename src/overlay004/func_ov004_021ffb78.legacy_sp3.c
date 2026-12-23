typedef unsigned char u8;
typedef unsigned short u16;

struct Work {
    u8 pad0[0x28];
    u16 x;
    u16 y;
    u8 pad2c[0xc];
    u8 b0 : 3;
    u8 active : 1;
    u8 b4 : 4;
};

struct Rect {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
};

extern struct Work *data_ov004_02293c94;

int func_ov004_021ffb78(struct Rect *r)
{
    struct Work *w = data_ov004_02293c94;

    if (!w->active)
        return 0;
    if (r->left > w->x)
        return 0;
    if (r->right < w->x)
        return 0;
    if (r->top > w->y)
        return 0;
    return r->bottom >= w->y ? 1 : 0;
}
