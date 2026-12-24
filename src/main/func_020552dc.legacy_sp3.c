extern int  func_020aaddc(void *);
extern int  GsMem_Alloc(int arg);
extern char *strcpy(int val, void *self);

int func_020552dc(void *self) {
    int result;

    if (self == 0) return 0;

    result = GsMem_Alloc(func_020aaddc(self) + 1);
    if (result != 0) {
        strcpy(result, self);
    }
    return result;
}
