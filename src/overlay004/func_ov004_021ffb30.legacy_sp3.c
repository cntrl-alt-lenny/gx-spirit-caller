typedef struct {
    unsigned short x;
    unsigned short y;
    unsigned short w;
    unsigned short h;
} SizeRect;

typedef struct {
    unsigned short left;
    unsigned short top;
    unsigned short right;
    unsigned short bottom;
} EdgeRect;

extern int func_ov004_021ffc50(EdgeRect *rect);

int func_ov004_021ffb30(SizeRect *src) {
    EdgeRect rect;

    rect.left = src->x;
    rect.top = src->y;
    rect.right = src->x + src->w;
    rect.bottom = src->y + src->h;
    return func_ov004_021ffc50(&rect);
}
