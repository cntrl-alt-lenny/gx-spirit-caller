extern void func_02021104(void);
extern void func_0200e9a8(void);
extern int data_020c3d68, data_02103cc0;
extern char data_ov006_021cf020[];
int func_ov006_021b2590(void) {
    func_02021104();
    if (*(int *)(data_ov006_021cf020 + 8) != 0) {
        func_0200e9a8();
        *(int *)0x04000540 = (data_020c3d68 << 1) | data_02103cc0;
    }
    return 1;
}
