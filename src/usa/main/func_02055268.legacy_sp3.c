extern int  func_020aace8(void *);
extern int  GsMem_Alloc(int arg);
extern char *strcpy(int val, void *self);

int func_02055268(void *self) {
    int result;

    if (self == 0) return 0;

    result = GsMem_Alloc(func_020aace8(self) + 1);
    if (result != 0) {
        strcpy(result, self);
    }
    return result;
}
