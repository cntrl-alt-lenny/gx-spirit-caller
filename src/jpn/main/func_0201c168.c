extern char *GetSystemWork(void);
extern void *func_ov000_021b2f18(int value);
extern void func_02018f88(unsigned int n);

void func_0201c168(void) {
    char *state = GetSystemWork();
    *(void **)(state + 0x810) = func_ov000_021b2f18(*(int *)(state + 0x818));
    func_02018f88(1);
}
