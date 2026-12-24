extern void func_02064db0(int *a, int *b);
extern int DArray_GetCount(int a);
extern int func_020618a8(void *self, int flag, int b, int c, int d);
extern int func_0206280c(void *self, int b, int c, int d);

void func_0206256c(void *self, int b, int c, int d) {
    if (*(int *)((char *)self + 0xc) != 5) {
        return;
    }
    func_02064db0(&b, &c);
    if (DArray_GetCount(*(int *)((char *)self + 0x98)) != 0) {
        func_020618a8(self, 0, b, c, d);
    } else {
        func_0206280c(self, b, c, d);
    }
}
