extern void func_02094500(void *dst, int val, int n);
extern void func_02070f40(int v);

void func_02041d6c(char *self) {
    func_02094500(self + 0x1134, 0, 100);
    *(int *)(self + 0x1170) = 0xb68;
    *(int *)(self + 0x1174) = *(int *)(self + 0x19c8);
    *(int *)(self + 0x117c) = 0x5ea;
    *(int *)(self + 0x1180) = *(int *)(self + 0x19cc);
    func_02070f40((int)(self + 0x1134));
}
