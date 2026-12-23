extern void *data_0219e878;
extern void *data_0219e87c;
extern void *data_0219e880;
extern void *data_0219e884;
extern char data_021014c0[];
extern char data_021014dc[];
extern void *func_020658c0(void *param0, int param1);

int func_02065818(void) {
    if (data_0219e884 == 0) {
        data_0219e884 = func_020658c0(data_0219e87c, (int)data_021014c0);
    }
    if (data_0219e880 == 0) {
        data_0219e880 = func_020658c0(data_0219e878, (int)data_021014dc);
    }
    if (data_0219e884 == 0 || data_0219e880 == 0) {
        return 0;
    }
    return 1;
}
