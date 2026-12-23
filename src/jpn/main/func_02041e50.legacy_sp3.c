extern void func_020926d0(char *p);
extern void func_02092660(void *p);
extern void func_02091a0c(char *self);

void func_02041e50(char *self) {
    if (*(unsigned char *)(self + 0x1000) != 0xff) {
        return;
    }
    func_020926d0(self + 0x1bf4);
    *(int *)(self + 0x1c0c) = 1;
    func_02092660(self + 0x1bf4);
    if (*(int *)(self + 0x1ba0) != 0) {
        func_02091a0c(self + 0x1b34);
    }
}
