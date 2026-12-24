/* func_ov006_021c5bf4: configure a display register, then build+submit a
 * command record and release the handle; return 1. (0201e564 command-record
 * family, with a leading 0x0400000a config.) */
extern int  func_02006bf0(void *p, int b, int c);
extern void func_0201d428(void *cmd);
extern void func_0201e564(void *cmd);
extern void Task_Invoke(int h);
extern char data_ov006_021ce04c[];
int func_ov006_021c5bf4(int unused0) {
    volatile unsigned short *reg = (volatile unsigned short *)0x0400000a;
    char cmd[40];
    int h;
    *reg = (*reg & ~3) | 3;
    *reg = (*reg & 0x43) | 0xd00;
    h = func_02006bf0(data_ov006_021ce04c, 4, 0);
    func_0201d428(cmd);
    *(int *)(cmd + 0) = h;
    *(unsigned short *)(cmd + 20) = (*(unsigned short *)(cmd + 20) & ~15) | 1;
    *(int *)(cmd + 8) = 0x6800;
    *(int *)(cmd + 12) = 0x66e0;
    *(short *)(cmd + 16) = 480;
    func_0201e564(cmd);
    Task_Invoke(h);
    return 1;
}
