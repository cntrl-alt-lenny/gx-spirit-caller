typedef struct {
    char pad[0x24];
    unsigned int f24;
} Arg_020051cc;

extern int data_02102b9c[];
extern void func_02003e78(void);
extern void func_020048a4(Arg_020051cc *a0, int a1, int a2, int a3, int a4, int a5, void *fn);

void func_020051b0(Arg_020051cc *a0, int a1, int a2, int a3, int a4, int a5) {
    data_02102b9c[2] = (a0->f24 << 11) >> 28;
    func_020048a4(a0, a1, a2, a3, a4, a5, func_02003e78);
}
