typedef struct {
    unsigned char buf[2][0x400];
    int handles[2];
    int thread;
} Work;

extern Work *data_ov004_02293cb0;
extern void *func_ov004_021ff9a0(int size, int align);
extern void func_02094504(int value, void *dest, int size);
extern int func_ov004_021fe9f0(int count, void *buf, int size);
extern int func_ov004_02200b60(int a, void (*func)(void), int b, int c);
extern void func_ov004_022003d0(void);

void func_ov004_02200420(void) {
    int i;

    data_ov004_02293cb0 = func_ov004_021ff9a0(0x80c, 4);
    func_02094504(0x200, data_ov004_02293cb0, 0x800);
    for (i = 0; i < 2; i++) {
        data_ov004_02293cb0->handles[i] = func_ov004_021fe9f0(0x40, data_ov004_02293cb0->buf[i], 8);
    }
    data_ov004_02293cb0->thread = func_ov004_02200b60(1, func_ov004_022003d0, 0, 0xc8);
}
