extern void Fill32(int value, void *dest, int size);
/* The original caller supplies self although this initializer ignores it. */
extern int func_ov006_021b8c30();
extern int func_ov006_021b8af4(void *self);
extern void func_02012470(int index, unsigned char *dst);
extern int func_ov006_021b7bfc(void *self);
extern int func_ov006_021b7d80(void *self);
extern int func_ov006_021b7b94(void *self, int idx, int value);
extern int func_ov006_021b7bc0(void *self, int i, int j, int v);
extern int func_ov006_021b7ab0(char *self, int b);
extern char data_ov006_0224f328[];
extern char data_02103fcc[];
int func_ov006_021b6264(char *self) {
    int i, j;
    Fill32(0, data_ov006_0224f328, 0xca98);
    func_ov006_021b8c30(self);
    func_ov006_021b8af4(self);
    func_02012470(*(int *)(data_02103fcc + 0xc3c), (unsigned char *)self);
    *(int *)(self + 0x6294) = 1;
    func_ov006_021b7bfc(self);
    func_ov006_021b7d80(self);
    *(int *)(self + 0x6294) = 0;
    for (i = 0; i < 5; i++) {
        if ((unsigned)(i - 1) <= 1) {
            func_ov006_021b7b94(self, i, 1);
            func_ov006_021b7bc0(self, i, 0, -1);
            func_ov006_021b7bc0(self, i, 1, -1);
            func_ov006_021b7bc0(self, i, 2, -1);
            func_ov006_021b7bc0(self, i, 3, -1);
            func_ov006_021b7bc0(self, i, 4, -1);
            func_ov006_021b7bc0(self, i, 5, -1);
            func_ov006_021b7bc0(self, i, 6, -1);
            func_ov006_021b7ab0(self, i);
        }
    }
    for (j = 0; j < 5; j++) {
        ((unsigned short *)(self + 0x8174))[j] = ((unsigned short *)(self + 0x816a))[j];
    }
    return 1;
}
