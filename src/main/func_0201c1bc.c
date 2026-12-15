extern char *GetSystemWork(void);
/* The encoded call targets 0x021b3004, which has no symbol entry. */
extern void *func_ov000_021b3004(void *arg);
extern void func_02018fbc(unsigned int n);

void func_0201c1bc(void) {
    char *state = GetSystemWork();
    *(void **)(state + 0x810) = func_ov000_021b3004(*(void **)(state + 0x818));
    func_02018fbc(1);
}
