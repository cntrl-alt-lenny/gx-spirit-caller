typedef unsigned short u16;

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Rect;

void func_ov004_021ff544(u16 x, u16 y, u16 width, u16 height, Rect *out) {
    out->x = x;
    out->y = y;
    out->width = width;
    out->height = height;
}
