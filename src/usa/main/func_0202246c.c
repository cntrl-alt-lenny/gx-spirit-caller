extern int func_020221f8(int idx);
extern int func_0202221c(void *base, int i);

int func_0202246c(void *base, int mode, int val) {
    int r = 0;
    switch (mode) {
    case 1:
        if (val >= 0x20) {
            r = func_0202221c(base, val - 0x20);
        } else {
            r = func_020221f8(val);
        }
        break;
    case 0:
        r = val;
        break;
    }
    return r;
}
