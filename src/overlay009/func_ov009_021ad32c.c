/* Overlay start-up: clears OAM, palettes and VRAM, maps the VRAM banks, sets the background
 * registers of both screens and runs the overlay's own initialisers. */
typedef unsigned int u32;
typedef unsigned short u16;
extern int func_020139b4(void);
extern int func_020373cc(int,int,int,int);
extern void func_02094504(int,void*,int);
extern void func_02094550(int*,int*,unsigned int);
extern void func_0200592c(void);
extern void func_0208d1e4(int);
extern int func_0208cc90(void);
extern void func_0208da2c(int);
extern void func_0208d7ac(int);
extern void func_0208d8c0(int);
extern void func_0208d4f0(int);
extern void func_0208d3fc(int);
extern void func_0208d138(int);
extern void func_0208d0bc(int);
extern void func_0208cfa4(int);
extern void func_0201d5c0(int,int);
extern void func_0208c8cc(u32,u32,u32);
extern void func_0208c8b0(u32);
extern void func_0208c940(void);
extern void func_02005bfc(int flags);
extern void func_02005ee0(void);
extern int func_02021064(void);
extern int func_02021190(int,int);
extern int func_020211b4(int,int);
extern void func_0200ad0c(int);
extern int func_0200f854(u16,u16,u32,u32,u32);
extern void func_0208c884(u16*,int);
extern int func_ov009_021ab848(int*);
extern int func_ov009_021ab1bc(void*);
extern int func_0202adf8(int);
extern void func_0202ae1c(int);
extern void func_0202c070(int);
extern void func_02001ba4(void);
extern void func_0200197c(int,int,int);
extern void func_02001d68(int);
extern int data_021040ac[];
extern int data_02103da0[];
extern int data_020c3e48[];
extern int data_ov009_021adc54[];
extern char data_ov009_021adc00[];
extern char data_ov009_021adc9c[];
extern char data_ov009_021adcd8[];
extern int data_020b4728[];
typedef struct { u32 x; u32 mode:3; u32 rest:29; } Settings;
extern Settings data_02104f4c;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
static inline void setBgPriority(vu16 *bg, int priority) { *bg = (u16)((*bg & ~3) | priority); }
static inline void setBgControl(vu16 *bg, int size, int color, int screenBase, int charBase) {
    *bg = (u16)((*bg & 0x43) | (size << 14) | (color << 7) | (screenBase << 8) | (charBase << 2));
}
static inline void setMainPlanes(int planes) { *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | (planes << 8); }
static inline void setSubPlanes(int planes) { *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | (planes << 8); }
static inline void setSubSpriteMapping(int mapping) { *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & 0xffcfffef) | mapping; }
static inline void setLcdSwap(int swap) { *(vu16 *)0x04000304 = (u16)((*(vu16 *)0x04000304 & ~0x8000) | (swap << 15)); }

int func_ov009_021ad32c(void) {
    if (data_021040ac[9] != 0) {
        func_020373cc(func_020139b4()+15,1,0,-1);
        data_021040ac[9] = 0;
    }
    func_02094504(0xc0,(void*)0x07000000,0x400);
    func_02094504(0xc0,(void*)0x07000400,0x400);
    func_02094504(0,(void*)0x05000000,0x400);
    func_02094504(0,(void*)0x05000400,0x400);
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0,(void*)0x06800000,0xa4000);
    func_0208cc90();
    func_0208da2c(4);
    func_0208d7ac(0x40);
    func_0208d8c0(0x10);
    func_0208d4f0(3);
    func_0208d3fc(0x20);
    setBgPriority((vu16 *)0x04000008, 1);
    setBgPriority((vu16 *)0x0400000a, 0);
    setBgControl((vu16 *)0x0400000a, 0, 0, 29, 2);
    setBgPriority((vu16 *)0x0400000c, 0);
    setBgControl((vu16 *)0x0400000c, 0, 0, 30, 2);
    setBgControl((vu16 *)0x0400000e, 0, 1, 31, 0);
    setBgPriority((vu16 *)0x0400000e, 3);
    func_0208d138(0x80);
    func_0208d0bc(8);
    func_0208cfa4(0x100);
    setSubSpriteMapping(0x200010);
    func_0201d5c0(9,2);
    setBgControl((vu16 *)0x0400100e, 0, 1, 15, 0);
    setBgPriority((vu16 *)0x0400100e, 3);
    setBgControl((vu16 *)0x04001008, 2, 0, 11, 0);
    setBgPriority((vu16 *)0x04001008, 0);
    setBgControl((vu16 *)0x0400100a, 2, 0, 13, 0);
    setBgPriority((vu16 *)0x0400100a, 1);
    setLcdSwap(1);
    func_0208c8cc(1,0,1);
    func_0208c8b0(0);
    setMainPlanes(0);
    func_0208c940();
    setSubPlanes(0);
    *(vu32 *)0x04001000 |= 0x10000;
    data_02103da0[0] = 1;
    data_020c3e48[0] = 0;
    func_02005bfc(3);
    func_02005ee0();
    func_02021064();
    func_02021190(0,1);
    func_020211b4(3,8);
    func_0200ad0c(8);
    func_0200f854(3,0x20,0x18000,0,0x3000);
    func_0208c884((u16*)0x0400006c,-16);
    func_0208c884((u16*)0x0400106c,-16);
    func_ov009_021ab848(data_ov009_021adc54);
    func_ov009_021ab1bc(data_ov009_021adc00);
    func_0202adf8((int)data_ov009_021adc9c);
    func_0202ae1c(data_02104f4c.mode);
    func_0202c070(data_02104f4c.mode);
    func_02001ba4();
    func_0200197c(0x24,(int)data_ov009_021adcd8,0x90000);
    func_02001d68(data_02104f4c.mode);
    func_02094550(data_020b4728,(int*)0x050004e0,0x20);
    return 1;
}
