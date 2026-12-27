extern void func_02064db0(char **str, int *len);
extern int DArray_GetCount(void *array);
extern int func_020618a8(void *self, int flag, char *b, int c, int d);
extern int func_0206280c(void *self, char *b, int c, int sel);

void func_0206256c(void *self, char *b, int c, int d) {
    if (*(int *)((char *)self + 0xc) != 5) {
        return;
    }
    func_02064db0(&b, &c);
    if (DArray_GetCount(*(void **)((char *)self + 0x98)) != 0) {
        func_020618a8(self, 0, b, c, d);
    } else {
        func_0206280c(self, b, c, d);
    }
}
