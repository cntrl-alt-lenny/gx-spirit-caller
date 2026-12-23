/* Set the scene up: clear video memory, map the banks, choose the layers of both screens, load
 * the text for the saved language when this is the first step, and open the two panes. Answers 1:
 * done. */
typedef unsigned int u32;
typedef unsigned short u16;

#define REG32(a) (*(volatile u32 *)(a))
#define REG16(a) (*(volatile u16 *)(a))

extern void func_02094410(int value, void *dest, int size);
extern void func_02005910(void);
extern void func_02005be0(int flags);
extern void func_02005ec4(void);
extern void func_0201d56c(int bg, int mode);
extern int func_0202ada4(int);
extern void func_0202adc8(int language);
extern void func_0202c01c(int language);
extern void func_02001d48(int language);
extern void func_0208c79c(u16 *reg, int brightness);
extern void func_0208c7c8(u32 mode);
extern void func_0208c7e4(u32 dispMode, u32 bgMode, u32 bg0As3d);
extern int func_0208cba8(void);
extern void func_0208cebc(int banks);
extern void func_0208cfd4(int banks);
extern void func_0208d050(int banks);
extern void func_0208d0fc(int banks);
extern void func_0208d60c(int banks);
extern void func_0208d6c4(int banks);
extern void func_0208d7d8(int banks);
extern void func_0208d944(int banks);
typedef struct { u32 unused; u32 language : 3; u32 : 29; } SaveHeader;
extern SaveHeader data_02104e6c;

/* One object: other files (func_ov014_021b264c, Ov014_UpdatePanes) reach +0x44 through its start
 * too, and the text part is the 60 bytes func_0202ada4 clears. symbols.txt also names the text
 * part on its own (data_ov014_021b4f48), so its address is taken under that name. */
typedef struct { int step, timer; char text[60]; int textLoaded; } Ov014Work;
extern Ov014Work data_ov014_021b4f40;
extern char data_ov014_021b4f48[];               /* data_ov014_021b4f40.text */
extern char data_ov014_021b4f88[];
extern char data_ov014_02234ff4[];
extern char data_ov014_02234f94[];
extern void func_0200195c(int, void *, int);
extern void func_02001ba8(u16 *out, u16 c1, u16 c2);
extern void func_0209445c(void *src, void *dest, int size);
extern void func_0208c858(void);
extern int func_ov014_021b264c(char *self);
extern int func_ov014_021b3b20(void *);

int func_ov014_021b2180(void) {
    u16 palette[16];

    func_02094410(0xc0, (void *)0x07000000, 0x400);
    func_02094410(0xc0, (void *)0x07000400, 0x400);
    func_02094410(0, (void *)0x05000000, 0x400);
    func_02094410(0, (void *)0x05000400, 0x400);
    func_02005910();
    func_0208d0fc(0x1ff);
    func_02094410(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    {
        u16 power = REG16(0x04000304);
        power |= 0x8000;
        REG16(0x04000304) = power;
    }
    func_0208c7e4(1, 0, 0);

    func_0208d944(6);
    func_0208d6c4(0x10);
    func_0208d7d8(1);
    func_0208d60c(0x20);
    REG32(0x04000000) = (REG32(0x04000000) & 0xffcfffef) | 0x200010;
    func_0201d56c(4, 2);
    REG16(0x0400000e) = (REG16(0x0400000e) & 0x43) | 0xf80;
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 3;
    func_0208c7c8(0);
    func_0208d050(0x80);
    func_0208cfd4(8);
    func_0208cebc(0x100);
    REG32(0x04001000) = (REG32(0x04001000) & 0xffcfffef) | 0x200010;
    func_0201d56c(9, 2);
    REG16(0x0400100e) = (REG16(0x0400100e) & 0x43) | 0xf00;
    REG16(0x0400100e) = (REG16(0x0400100e) & ~3) | 3;
    REG16(0x0400100c) = (REG16(0x0400100c) & 0x43) | 0xe00;
    REG16(0x0400100c) = (REG16(0x0400100c) & ~3) | 2;
    REG16(0x0400100a) = (REG16(0x0400100a) & 0x43) | 0x8d00;
    REG16(0x0400100a) = (REG16(0x0400100a) & ~3) | 1;
    REG16(0x04001008) = (REG16(0x04001008) & 0x43) | 0x8b00;
    REG16(0x04001008) = REG16(0x04001008) & ~3;
    REG32(0x04000000) &= ~0x1f00;
    func_0208c858();
    REG32(0x04001000) &= ~0x1f00;
    REG32(0x04001000) |= 0x10000;
    func_02005be0(3);
    func_02005ec4();
    data_ov014_021b4f40.textLoaded = 0;
    if (data_ov014_021b4f40.step == 0) {
        func_0202ada4((int)data_ov014_021b4f48);
        func_0202adc8(data_02104e6c.language);
        func_0202c01c(data_02104e6c.language);
        data_ov014_021b4f40.textLoaded = 1;
    }
    func_0200195c(4, data_ov014_021b4f88, 0x80000);
    func_02001d48(data_02104e6c.language);
    func_02001ba8(palette, 0x7fff, 0x810);
    func_0209445c(palette, (void *)0x05000400, 0x20);
    func_0208c79c((u16 *)0x0400006c, -16);
    func_0208c79c((u16 *)0x0400106c, -16);
    if (data_ov014_021b4f40.textLoaded == 0)
        func_ov014_021b3b20(data_ov014_02234ff4);
    func_ov014_021b264c(data_ov014_02234f94);
    data_ov014_021b4f40.step = 0;
    return 1;
}
