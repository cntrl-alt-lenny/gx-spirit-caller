extern int *data_0219a85c;
extern char data_020c6944[];
extern char data_020c6958[];
extern int data_0219a868[];
extern int func_0202b0ac(int a);
extern int func_0202b060(int a);
extern void func_02098294(char *b);
extern void func_02097f44(char *b, char *s);
extern void func_02097db0(char *b, int n, int z);
extern void func_0209281c(void *p, int n);
extern void func_02038a84(char *b, void *p, int n);
extern void func_02097efc(char *b);

int *func_0202b154(int a) {
    char buf[0x48];
    int n;
    int start;
    int len;
    if (*data_0219a85c != 0) {
        return (int *)func_0202b0ac(a);
    }
    n = func_0202b060(a) << 3;
    func_02098294(buf);
    func_02097f44(buf, data_020c6944);
    func_02097db0(buf, n, 0);
    func_0209281c(data_0219a868, 0x200);
    func_02038a84(buf, data_0219a868, 12);
    func_02097efc(buf);
    start = data_0219a868[0];
    len = data_0219a868[2] - start;
    func_02098294(buf);
    func_02097f44(buf, data_020c6958);
    func_02097db0(buf, start, 0);
    func_0209281c(data_0219a868, 0x200);
    func_02038a84(buf, data_0219a868, len);
    func_02097efc(buf);
    return data_0219a868;
}
