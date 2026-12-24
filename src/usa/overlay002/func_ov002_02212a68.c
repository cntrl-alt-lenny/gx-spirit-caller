extern int func_ov002_0223de48(void *self, int i, int *out);
extern int func_ov002_02257564(void *self, int a, int b);
extern int func_ov002_021de820(void *self, int a, int b);

int func_ov002_02212a68(void *self, int unused1) {
    int v;
    int a;
    int b;
    if (func_ov002_0223de48(self, 0, &v)) {
        a = v & 0xff;
        b = ((unsigned short)v >> 8) & 0xff;
        if (func_ov002_02257564(self, a, b)) {
            func_ov002_021de820(self, a, b);
        }
    }
    return 0;
}
