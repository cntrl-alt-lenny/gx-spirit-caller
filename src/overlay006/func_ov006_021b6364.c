extern void Fill32(int value, void *dest, int size);
/* The original caller supplies self although this initializer ignores it. */
extern int func_ov006_021b8d30();
extern int func_ov006_021b8bf4(void *self);
extern void func_020124a4(int index, unsigned char *dst);
extern int func_ov006_021b7cfc(void *self);
extern int func_ov006_021b7e80(void *self);
extern int func_ov006_021b7c94(void *self, int idx, int value);
extern int func_ov006_021b7cc0(void *self, int i, int j, int v);
extern int func_ov006_021b7bb0(char *self, int b);
extern char data_ov006_0224f448[];
extern char data_021040ac[];
int func_ov006_021b6364(char *self) {
    int i, j;
    Fill32(0, data_ov006_0224f448, 0xca98);
    func_ov006_021b8d30(self);
    func_ov006_021b8bf4(self);
    func_020124a4(*(int *)(data_021040ac + 0xc3c), (unsigned char *)self);
    *(int *)(self + 0x6294) = 1;
    func_ov006_021b7cfc(self);
    func_ov006_021b7e80(self);
    *(int *)(self + 0x6294) = 0;
    for (i = 0; i < 5; i++) {
        if ((unsigned)(i - 1) <= 1) {
            func_ov006_021b7c94(self, i, 1);
            func_ov006_021b7cc0(self, i, 0, -1);
            func_ov006_021b7cc0(self, i, 1, -1);
            func_ov006_021b7cc0(self, i, 2, -1);
            func_ov006_021b7cc0(self, i, 3, -1);
            func_ov006_021b7cc0(self, i, 4, -1);
            func_ov006_021b7cc0(self, i, 5, -1);
            func_ov006_021b7cc0(self, i, 6, -1);
            func_ov006_021b7bb0(self, i);
        }
    }
    for (j = 0; j < 5; j++) {
        ((unsigned short *)(self + 0x8174))[j] = ((unsigned short *)(self + 0x816a))[j];
    }
    return 1;
}
