/* Set the scene up: clear video memory, map the banks, choose the four background layers of
 * both screens, load the text and icon pieces for the saved language, build the layout, and put
 * the layers in order. Answers 1: done. */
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
extern void func_0208cf48(int banks);
extern void func_0208cfd4(int banks);
extern void func_0208d050(int banks);
extern void func_0208d0fc(int banks);
extern void func_0208d60c(int banks);
extern void func_0208d6c4(int banks);
extern void func_0208d7d8(int banks);
extern void func_0208d944(int banks);
extern void func_0208e2f4(void *reg, int planes, int brightness);
typedef struct { u32 unused; u32 language : 3; u32 : 29; } SaveHeader;
extern SaveHeader data_02104e6c;

typedef struct Layout Layout;
extern Layout data_ov003_021cf5ec;
extern char data_ov003_021cf588[];
typedef struct { char pad0[0x38]; void *unk38; } SystemWork;
extern SystemWork data_02103fcc;
extern void func_02001a14(int);
extern void func_02093110(void);
extern void func_020a985c(void *);
extern int func_ov003_021ca1dc(Layout *layout);

int func_ov003_021c9c80(void) {
    REG32(0x04000000) = REG32(0x04000000) & ~0x1f00;
    REG32(0x04001000) = REG32(0x04001000) & ~0x1f00;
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

    func_0208d944(1);
    func_0208d6c4(0x10);
    func_0208d7d8(2);
    func_0208d60c(0x20);
    REG32(0x04000000) = (REG32(0x04000000) & 0xffcfffef) | 0x200010;
    func_0201d56c(4, 2);
    REG16(0x0400000e) = (REG16(0x0400000e) & 0x43) | 0x1f00;
    REG16(0x0400000c) = (REG16(0x0400000c) & 0x43) | 0x5d80;
    REG16(0x0400000a) = (REG16(0x0400000a) & 0x43) | 0x5b00;
    REG16(0x04000008) = (REG16(0x04000008) & 0x43) | 0x1a00;
    func_0208c7c8(0);
    func_0208d050(4);
    func_0208cf48(0x80);
    func_0208cfd4(8);
    func_0208cebc(0x100);
    REG32(0x04001000) = (REG32(0x04001000) & 0xffcfffef) | 0x200010;
    func_0201d56c(9, 2);
    REG16(0x0400100e) = (REG16(0x0400100e) & 0x43) | 0x1f00;
    REG16(0x0400100c) = (REG16(0x0400100c) & 0x43) | 0x5d80;
    REG16(0x0400100a) = (REG16(0x0400100a) & 0x43) | 0x5b00;
    REG16(0x04001008) = (REG16(0x04001008) & 0x43) | 0x1a00;
    func_02005be0(3);
    func_02005ec4();
    func_0202ada4((int)data_ov003_021cf588);
    func_0202adc8(data_02104e6c.language);
    func_0202c01c(data_02104e6c.language);
    func_02001a14(6);
    func_02001d48(data_02104e6c.language);
    func_02093110();
    func_ov003_021ca1dc(&data_ov003_021cf5ec);
    func_0208e2f4((void *)0x04000050, 0, 0);
    func_0208e2f4((void *)0x04001050, 0, 0);
    func_0208c79c((u16 *)0x0400006c, 0);
    func_0208c79c((u16 *)0x0400106c, 0);
    func_020a985c(data_02103fcc.unk38);
    REG16(0x0400000e) = (REG16(0x0400000e) & ~3) | 3;
    REG16(0x0400000c) = (REG16(0x0400000c) & ~3) | 2;
    REG16(0x0400000a) = (REG16(0x0400000a) & ~3) | 1;
    REG16(0x04000008) = REG16(0x04000008) & ~3;
    REG16(0x0400100e) = (REG16(0x0400100e) & ~3) | 3;
    REG16(0x0400100c) = (REG16(0x0400100c) & ~3) | 2;
    REG16(0x0400100a) = (REG16(0x0400100a) & ~3) | 1;
    REG16(0x04001008) = REG16(0x04001008) & ~3;
    return 1;
}
