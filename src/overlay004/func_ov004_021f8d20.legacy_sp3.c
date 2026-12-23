extern char *data_ov004_0220b130[];
extern void *data_ov004_02293c38;

extern void *func_ov004_021e3b58(char *a0);
extern void *func_ov004_021fdd74(void *a0, int *a1, int a2);
extern void func_ov004_021f8cd4(int a0);
extern void func_ov004_02200b60(int a0, void (*a1)(int), int a2, int a3);

void func_ov004_021f8d20(int idx) {
    data_ov004_02293c38 = func_ov004_021fdd74(func_ov004_021e3b58(data_ov004_0220b130[idx]), 0, 4);
    func_ov004_02200b60(1, func_ov004_021f8cd4, 0, 0x78);
}
