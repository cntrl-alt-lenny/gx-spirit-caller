extern void func_02064d3c(char **str, int *len);
extern int DArray_GetCount(void *array);
extern int func_02061834(void *self, int flag, char *b, int c, int d);
extern int func_02062798(void *self, char *b, int c, int sel);

void func_020624f8(void *self, char *b, int c, int d) {
    if (*(int *)((char *)self + 0xc) != 5) {
        return;
    }
    func_02064d3c(&b, &c);
    if (DArray_GetCount(*(void **)((char *)self + 0x98)) != 0) {
        func_02061834(self, 0, b, c, d);
    } else {
        func_02062798(self, b, c, d);
    }
}
