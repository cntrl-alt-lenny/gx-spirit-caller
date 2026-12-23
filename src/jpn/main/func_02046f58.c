extern char *data_0219da0c;
extern int func_02045230(void);
extern void func_0204664c(int arg);
extern void func_02046334(void *arg0, void *arg1);
extern void func_02049308(int unused0, int unused1, int p2, int p3, int p4, int p5, int p6, int p7);

int func_02046f58(int unused, int a1, int a2, int a3, int a4, int a5, int a6) {
    if (func_02045230() != 0 || *(int *)(data_0219da0c + 0x24) < 3 || *(int *)(data_0219da0c + 0x24) == 4) {
        return 0;
    }
    *(int *)(data_0219da0c + 0x78) = a1;
    *(int *)(data_0219da0c + 0x7c) = a2;
    func_0204664c(4);
    func_02049308((int)(data_0219da0c + 0xe0), (int)(data_0219da0c + 0x1e0), (int)func_02046334, 0, a3, a4, a5, a6);
    return 1;
}
