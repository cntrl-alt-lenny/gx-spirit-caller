extern void func_02021104(void);
extern void func_0200e9a8(void);
extern int data_020c3d68, data_02103cc0;
extern char data_ov006_0224f26c[];
int func_ov006_021b5894(void) {
    func_02021104();
    if (*(int *)(data_ov006_0224f26c + 8) != 0) {
        func_0200e9a8();
        *(int *)0x04000540 = (data_020c3d68 << 1) | data_02103cc0;
    }
    return 1;
}
