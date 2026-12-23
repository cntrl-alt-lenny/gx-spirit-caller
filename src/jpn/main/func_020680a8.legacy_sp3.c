typedef struct {
    int f_0;
    int f_4;
    int f_8;
} state_3vc_t;
extern void func_020682f4(state_3vc_t *p);
extern void func_020552ac();
extern int func_02054e18(int unused0, int unused1, int unused2);
extern int data_0219e310;
void func_020680a8(char *o, int a, int b, int force, int c, int d) {
    if (force == 0 && data_0219e310 != 1) return;
    func_020552ac();
    *(int *)(o + 0) = b;
    *(int *)(o + 4) = a;
    *(int *)(o + 0x40) = 0;
    *(int *)(o + 0x44) = c;
    *(int *)(o + 0x48) = d;
    *(int *)(o + 0x28) = 0;
    *(int *)(o + 0x20) = func_02054e18(2, 2, 0);
    func_020682f4((state_3vc_t *)(o + 0x14));
    func_020682f4((state_3vc_t *)(o + 8));
}
