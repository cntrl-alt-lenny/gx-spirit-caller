extern char *data_0219d910;
extern void func_020926d0(char *p);
extern void func_02092660(void *p);

void func_02042140(int value) {
    func_020926d0(data_0219d910 + 0x11dc);
    *(int *)(data_0219d910 + 0x1000) = value;
    func_02092660(data_0219d910 + 0x11dc);
}
