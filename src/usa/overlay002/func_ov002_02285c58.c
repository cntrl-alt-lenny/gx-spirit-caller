extern void func_ov002_02285874(void *buf, int a);
extern void func_ov002_022858d8(int a);
extern int  func_ov002_02285ad0(int a);
extern void func_ov002_022858a4(void *buf, int a);
extern char data_ov002_022cd444[];

int func_ov002_02285c58(int a) {
    char buf[0xc8];
    if (*(int *)(data_ov002_022cd444 + 0x1cc) == 0) {
        func_ov002_02285874(buf, a);
        func_ov002_022858d8(a);
        *(int *)(data_ov002_022cd444 + 0x1e0) = func_ov002_02285ad0(a);
        *(int *)(data_ov002_022cd444 + 0x1cc) = 1;
        func_ov002_022858a4(buf, a);
    }
    return *(int *)(data_ov002_022cd444 + 0x1e0);
}
