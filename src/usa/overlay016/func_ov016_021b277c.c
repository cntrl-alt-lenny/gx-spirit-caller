typedef struct {
    unsigned short x, y;
    unsigned char width, height;
} Ov016Rect;
extern void func_020060f4(int *x, int *y);
extern void *func_02006190(void);
int func_ov016_021b277c(Ov016Rect *rect) {
    int x, y;
    func_020060f4(&x, &y);
    if (func_02006190() != 0) {
        if (rect->x <= x && rect->x + rect->width > x &&
            rect->y <= y && rect->y + rect->height > y) {
            return 1;
        }
    }
    return 0;
}

