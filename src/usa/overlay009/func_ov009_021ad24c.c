/* Overlay start-up: clears OAM, palettes and VRAM, maps the VRAM banks, sets the background
 * registers of both screens and runs the overlay's own initialisers. */
typedef unsigned int u32;
typedef unsigned short u16;
extern int func_02013980(void);
extern int func_0203737c(int,int,int,int);
extern void func_02094410(int,void*,int);
extern void func_0209445c(int*,int*,unsigned int);
extern void func_02005910(void);
extern void func_0208d0fc(int);
extern int func_0208cba8(void);
extern void func_0208d944(int);
extern void func_0208d6c4(int);
extern void func_0208d7d8(int);
extern void func_0208d408(int);
extern void func_0208d314(int);
extern void func_0208d050(int);
extern void func_0208cfd4(int);
extern void func_0208cebc(int);
extern void func_0201d56c(int,int);
extern void func_0208c7e4(u32,u32,u32);
extern void func_0208c7c8(u32);
extern void func_0208c858(void);
extern void func_02005be0(int flags);
extern void func_02005ec4(void);
extern int func_02021010(void);
extern int func_0202113c(int,int);
extern int func_02021160(int,int);
extern void func_0200acf0(int);
extern int func_0200f838(u16,u16,u32,u32,u32);
extern void func_0208c79c(u16*,int);
extern int func_ov009_021ab768(int*);
extern int func_ov009_021ab0dc(void*);
extern int func_0202ada4(int);
extern void func_0202adc8(int);
extern void func_0202c01c(int);
extern void func_02001b84(void);
extern void func_0200195c(int,int,int);
extern void func_02001d48(int);
extern int data_02103fcc[];
extern int data_02103cc0[];
extern int data_020c3d68[];
extern int data_ov009_021adb74[];
extern char data_ov009_021adb20[];
extern char data_ov009_021adbbc[];
extern char data_ov009_021adbf8[];
extern int data_020b4634[];
typedef struct { u32 x; u32 mode:3; u32 rest:29; } Settings;
extern Settings data_02104e6c;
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

int func_ov009_021ad24c(void) {
    if (data_02103fcc[9] != 0) {
        func_0203737c(func_02013980()+15,1,0,-1);
        data_02103fcc[9] = 0;
    }
    func_02094410(0xc0,(void*)0x07000000,0x400);
    func_02094410(0xc0,(void*)0x07000400,0x400);
    func_02094410(0,(void*)0x05000000,0x400);
    func_02094410(0,(void*)0x05000400,0x400);
    func_02005910();
    func_0208d0fc(0x1ff);
    func_02094410(0,(void*)0x06800000,0xa4000);
    func_0208cba8();
    func_0208d944(4);
    func_0208d6c4(0x40);
    func_0208d7d8(0x10);
    func_0208d408(3);
    func_0208d314(0x20);
    setBgPriority((vu16 *)0x04000008, 1);
    setBgPriority((vu16 *)0x0400000a, 0);
    setBgControl((vu16 *)0x0400000a, 0, 0, 29, 2);
    setBgPriority((vu16 *)0x0400000c, 0);
    setBgControl((vu16 *)0x0400000c, 0, 0, 30, 2);
    setBgControl((vu16 *)0x0400000e, 0, 1, 31, 0);
    setBgPriority((vu16 *)0x0400000e, 3);
    func_0208d050(0x80);
    func_0208cfd4(8);
    func_0208cebc(0x100);
    setSubSpriteMapping(0x200010);
    func_0201d56c(9,2);
    setBgControl((vu16 *)0x0400100e, 0, 1, 15, 0);
    setBgPriority((vu16 *)0x0400100e, 3);
    setBgControl((vu16 *)0x04001008, 2, 0, 11, 0);
    setBgPriority((vu16 *)0x04001008, 0);
    setBgControl((vu16 *)0x0400100a, 2, 0, 13, 0);
    setBgPriority((vu16 *)0x0400100a, 1);
    setLcdSwap(1);
    func_0208c7e4(1,0,1);
    func_0208c7c8(0);
    setMainPlanes(0);
    func_0208c858();
    setSubPlanes(0);
    *(vu32 *)0x04001000 |= 0x10000;
    data_02103cc0[0] = 1;
    data_020c3d68[0] = 0;
    func_02005be0(3);
    func_02005ec4();
    func_02021010();
    func_0202113c(0,1);
    func_02021160(3,8);
    func_0200acf0(8);
    func_0200f838(3,0x20,0x18000,0,0x3000);
    func_0208c79c((u16*)0x0400006c,-16);
    func_0208c79c((u16*)0x0400106c,-16);
    func_ov009_021ab768(data_ov009_021adb74);
    func_ov009_021ab0dc(data_ov009_021adb20);
    func_0202ada4((int)data_ov009_021adbbc);
    func_0202adc8(data_02104e6c.mode);
    func_0202c01c(data_02104e6c.mode);
    func_02001b84();
    func_0200195c(0x24,(int)data_ov009_021adbf8,0x90000);
    func_02001d48(data_02104e6c.mode);
    func_0209445c(data_020b4634,(int*)0x050004e0,0x20);
    return 1;
}
