extern char *GetSystemWork(void);
extern void *func_ov000_021b3004(int value);
extern void func_02018fbc(unsigned int n);

void func_0201c1bc(void) {
    char *state = GetSystemWork();
    *(void **)(state + 0x810) = func_ov000_021b3004(*(int *)(state + 0x818));
    func_02018fbc(1);
}
