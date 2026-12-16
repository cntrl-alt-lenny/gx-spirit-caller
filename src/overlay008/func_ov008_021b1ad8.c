typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
extern void func_02001d0c(state_t *p, int a, int b);
extern void func_02001e94(Dims02001e94 *p, unsigned short *dst, int val, int shift);
extern void func_02005088(int a0, int a1, int a2, int a3, int a4, int a5);
extern char *func_0202c46c(int idx);
extern int func_0208de94(void);
extern int func_0208e120(void);
extern void func_02094504(int, void *, int);
extern int *data_ov008_021b270c;
void func_ov008_021b1ad8(int arg) {
    signed char *text;
    int base;
    base = func_0208de94() + 0x24e0;
    func_02094504(0, (void *)base, 0x2d20);
    if (arg != 0 && *(text = (signed char *)data_ov008_021b270c[20]) != 0) {
        data_ov008_021b270c[13] = 4;
        func_02001d0c((state_t *)((char *)data_ov008_021b270c + 0x28), 0x13, 0x13);
        func_02005088((int)data_ov008_021b270c + 0x28, (int)text, base, 6, 4, 12);
        data_ov008_021b270c[26] = 1;
    } else {
        func_02001d0c((state_t *)((char *)data_ov008_021b270c + 0x28), 0x13, 0x13);
        data_ov008_021b270c[13] = 4;
        data_ov008_021b270c[18] |= 0x800000;
        data_ov008_021b270c[20] = (int)func_0202c46c(data_ov008_021b270c[4]);
        data_ov008_021b270c[26] = 1;
        data_ov008_021b270c[23] = arg;
    }
    func_02001e94((Dims02001e94 *)((char *)data_ov008_021b270c + 0x28), (unsigned short *)(func_0208e120() + 0xd8), 0x127, 1);
}
