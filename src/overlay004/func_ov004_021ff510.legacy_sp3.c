typedef struct {
    unsigned short x;
    unsigned short y;
} Point;

typedef struct {
    unsigned short left;
    unsigned short top;
    unsigned short right;
    unsigned short bottom;
} Rect;

void func_ov004_021ff510(Point *pos, Point *size, Rect *rect) {
    rect->left = pos->x;
    rect->top = pos->y;
    rect->right = pos->x + size->x;
    rect->bottom = pos->y + size->y;
}
