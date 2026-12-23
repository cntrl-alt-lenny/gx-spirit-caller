extern char *data_0219d910;
extern void func_020926d0(char *p);
extern void func_02092660(void *p);

int func_020431bc(void) {
    int value;
    func_020926d0(data_0219d910 + 0x11dc);
    value = *(int *)(data_0219d910 + 0x1000);
    func_02092660(data_0219d910 + 0x11dc);
    return value;
}
