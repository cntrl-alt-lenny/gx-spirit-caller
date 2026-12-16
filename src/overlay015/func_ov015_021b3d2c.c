typedef struct {
    unsigned int a, b;
    unsigned char _pad8[0x14];
    struct { unsigned int low8 : 8; unsigned int : 24; };
    unsigned char _pad20[4];
    struct { unsigned int : 17; unsigned int mid4 : 4; unsigned int : 11; };
} state_t;
typedef struct { short x, y, w, h; } Rect;
typedef struct {
    unsigned short field_00, field_02;
    Rect rect;
    unsigned short field_0c, field_0e;
} Layout;
extern void Fill32(int value, void *dest, int size);
extern int func_0202c0c0(int);
extern int func_020054a4(int, int);
extern void *Vram_GetBankBaseCD(void);
extern void func_02001d0c(state_t *p, int a, int b);
extern void func_02001c98(unsigned int a, unsigned int b);
extern void func_02005088(int a0, int a1, int a2, int a3, int a4, int a5);
extern void func_ov015_021b30f0(int sel, const short *rect, int tile, int palette);
extern state_t data_02102c90;
extern const Layout data_ov015_021b5a8c;
void func_ov015_021b3d2c(void) {
    int text = func_0202c0c0(0x6ff);
    int width = func_020054a4(text, 14);
    Rect rect = data_ov015_021b5a8c.rect;
    char *vram = Vram_GetBankBaseCD();
    func_02001d0c(&data_02102c90, rect.w, rect.h);
    Fill32(0, vram, (rect.w * rect.h + 1) << 5);
    if (width >= 0xce) width = 16;
    else width = ((0xd0 - width) >> 1) + 12;
    func_02001c98(15, 1);
    func_02005088((int)&data_02102c90, text, (int)(vram + 32), width, 0x68, 14);
    func_ov015_021b30f0(4, &rect.x, 1, 15);
}
