extern void *data_0219d8f4;
extern void func_020926d0(char *p);
extern void func_02092660(void *p);

int func_0204029c(void) {
    int result;
    if (data_0219d8f4 == 0) {
        return 0x16;
    }
    func_020926d0((char *)data_0219d8f4 + 0x13d8);
    result = *(int *)((char *)data_0219d8f4 + 0x1004);
    func_02092660((char *)data_0219d8f4 + 0x13d8);
    return result;
}
