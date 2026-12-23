typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
typedef struct { unsigned int f_0, f_4; } Dims02001e94;
typedef struct { unsigned int pad; unsigned int low3:3; unsigned int:29; } T02104f4c;
extern state_t data_02102c90;
extern T02104f4c data_02104f4c;
extern void func_02001d68(int arg);
extern void func_02001d0c(state_t *p, int a, int b);
extern void *Vram_GetBankBaseE(void);
extern void func_02094504(int a, void *b, int c);
extern char *func_0202c0c0(int id);
extern int func_020054a4(char *a, int b);
extern void func_02004f58(int a, char *b, int c, int d, int e, int f);
extern void *func_0208e1ac(void);
extern void func_02001e94(Dims02001e94 *p, unsigned short *dst, int val, int shift);
void func_ov004_021d0e98(int enable) {
    int i;

    func_02001d68(data_02104f4c.low3);
    func_02001d0c(&data_02102c90, 10, 3);
    for (i = 0; i < 2; i++) {
        int tile = 0xf1 + i * 0x1e;
        int col = i * 11;
        char *base = Vram_GetBankBaseE();
        func_02094504(0, base + tile * 32, 0x3c0);
        if (enable) {
            char *text = func_0202c0c0(i + 0x1d);
            base = Vram_GetBankBaseE();
            int offset = i == 0 ? 1 : 0;
            func_02004f58((int)&data_02102c90, text, (int)(base + tile * 32),
                          offset * 3 + (0x28 - func_020054a4(text, 12) / 2), 6, 12);
            func_02001e94((Dims02001e94 *)&data_02102c90,
                          (unsigned short *)((char *)func_0208e1ac() + 0x44a) + col, tile, 1);
        }
    }
}
