extern int func_020221f8(int idx);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_02021278(void *);
extern int func_ov008_021aecd8(int thr);
extern int func_ov008_021aed30(int thr);
extern char data_ov008_021b2d8c[];
typedef struct { unsigned short a, b, flag; unsigned char pad[0xa4]; unsigned short tail; } State;
extern State data_ov008_021b2cc4;
extern char data_ov008_021b269c[];
void func_ov008_021aedf4(void) {
    int row, index, bit; int *word; int value;
    func_020221e0(0, func_020221f8(0) & ~2);
    func_02021278(*(void **)(data_ov008_021b2d8c + 8));
    row = func_ov008_021aecd8(data_ov008_021b2cc4.a + data_ov008_021b2cc4.b);
    index = func_ov008_021aed30(data_ov008_021b2cc4.a + data_ov008_021b2cc4.b);

    ((int *)(data_ov008_021b269c + row * 52))[index / 32] |= 1 << (func_ov008_021aed30(data_ov008_021b2cc4.a + data_ov008_021b2cc4.b) % 32);
    data_ov008_021b2cc4.flag = 1;
    data_ov008_021b2cc4.tail = 0;
}







