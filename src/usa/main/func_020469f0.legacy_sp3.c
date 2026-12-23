extern unsigned char *data_0219da0c;
extern int func_0204f87c(int *a0);
extern int func_0204f924(int *a0);

int func_020469f0(int *out) {
    if (data_0219da0c == 0) return 0;
    *out = (int)(data_0219da0c + 0x61c);
    if (*(volatile unsigned char *)(data_0219da0c + 0x369) == 2 ||
        *(volatile unsigned char *)(data_0219da0c + 0x369) == 3) {
        return func_0204f87c(out);
    } else {
        return func_0204f924(out);
    }
}
