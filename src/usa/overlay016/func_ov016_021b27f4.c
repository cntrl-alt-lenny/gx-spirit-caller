typedef struct {
    unsigned short x, y;
    unsigned char w, h;
} Rect;
extern void func_0200612c(int *out_a, int *out_b);
extern unsigned int func_02006160(void);
int func_ov016_021b27f4(Rect *rect) {
    int x, y;
    func_0200612c(&x, &y);
    if (func_02006160() != 0 && rect->x <= x &&
        rect->x + rect->w > x && rect->y <= y &&
        rect->y + rect->h > y)
        return 1;
    return 0;
}
