extern void Task_InvokeLocked(void *p);
extern void func_0208f2a4(void);
extern void func_0208f2fc(void *a, int b, int n);
extern void func_0208f370(void);
extern char *data_ov017_021b867c[];
void func_ov017_021b6674(void) {
    int i;
    int slot;
    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0: slot = 2; break;
        case 1: slot = 3; break;
        case 2: slot = 4; break;
        }
        if (data_ov017_021b867c[i]) {
            func_0208f370();
            func_0208f2fc(data_ov017_021b867c[i] + 0x28, slot << 9, 0x200);
            func_0208f2a4();
            Task_InvokeLocked(data_ov017_021b867c[i]);
            data_ov017_021b867c[i] = 0;
        }
    }
}
