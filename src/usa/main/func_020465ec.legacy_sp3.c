extern int func_0204f924(int *a0);
extern int func_0204fa08(int index, int count);

int func_020465ec(int code) {
    int data;
    int count;
    int i;
    unsigned char *p;
    count = func_0204f924(&data);
    i = 0;
    if (count > 0) {
        p = (unsigned char *)data;
        do {
            if (code == *p) break;
            i++;
            p++;
        } while (i < count);
    }
    if (i == count) return 0;
    return func_0204fa08(i, count);
}
