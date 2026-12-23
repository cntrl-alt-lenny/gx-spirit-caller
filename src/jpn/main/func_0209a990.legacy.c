extern int data_021a82fc;
extern void func_0209af20(int a);
extern void func_0209af5c(int a, int b, int c);

int func_0209a990(int mode, int a, int skip, int flag) {
    if (mode != 0) {
        if (mode == 1) {
            if (skip == 0 && (unsigned int)(*(int *)0x027ffc3c - data_021a82fc) <= 7) {
                return 0;
            }
            if (a != 0) {
                if (flag != 0) {
                    func_0209af20(a);
                } else {
                    func_0209af5c(a, 0, 0);
                }
            }
            *(unsigned short *)0x04000304 |= 1;
        }
    } else {
        *(unsigned short *)0x04000304 &= ~1;
        data_021a82fc = *(int *)0x027ffc3c;
        if (a != 0) {
            if (flag != 0) {
                func_0209af20(a);
            } else {
                func_0209af5c(a, 0, 0);
            }
        }
    }
    return 1;
}
