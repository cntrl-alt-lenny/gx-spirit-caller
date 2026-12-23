extern void *data_0219dba0;
extern int func_02047790(void);
extern int func_02043868(int a, int b, char *buf, int size);
extern int func_02048fc4(int id, char *a, char *b);

int func_02049610(int a, int b) {
    char buf[0x100];
    int n;
    if (data_0219dba0 == 0 || func_02047790() == 0) {
        return 0;
    }
    n = func_02043868(a, b, buf, 0xff);
    if (n == -1) {
        return 0;
    }
    buf[n] = 0;
    return func_02048fc4(-1, 0, buf) == 0;
}
