typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Rect;

typedef struct {
    u8 pad00[0x28];
    u16 x;
    u16 y;
    u8 pad2c[0x38 - 0x2c];
    u8 flag0 : 1;
    u8 active : 1;
} Work;

extern Work *data_ov004_02293c94;

int func_ov004_021ffc50(const Rect *rect)
{
    Work *work = data_ov004_02293c94;

    if (!work->active) {
        return 0;
    }
    if (rect->left > work->x) {
        return 0;
    }
    if (rect->right < work->x) {
        return 0;
    }
    if (rect->top > work->y) {
        return 0;
    }
    return rect->bottom >= work->y ? 1 : 0;
}
