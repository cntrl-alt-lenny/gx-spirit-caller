extern void func_020060f4(int *out_a, int *out_b);
extern void *func_02006190(void);

int func_ov009_021ac378(int dummy, unsigned short *rect) {
    int x, y;
    func_020060f4(&x, &y);
    if (func_02006190() != 0 && rect[0] <= x &&
        rect[0] + rect[2] > x && rect[1] <= y &&
        rect[1] + rect[3] > y)
        return 1;
    return 0;
}
