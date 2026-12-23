extern int func_ov002_0223de48(void *self, int flag, int *outPtr);
extern int func_ov002_0223dda4(void *node, int idx);
extern int func_ov002_021d6718(void *self, int a, int b, int c, int d);

int func_ov002_02214b68(void *self) {
    if (func_ov002_0223de48(self, 0, 0) != 0) {
        int v = func_ov002_0223dda4(self, 0);
        func_ov002_021d6718(self, v & 0xff, ((unsigned short)v >> 8) & 0xff, 0, 0);
    }
    return 0;
}
