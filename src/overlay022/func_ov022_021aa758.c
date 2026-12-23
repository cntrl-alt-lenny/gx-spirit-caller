typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { void *vtable; int a,b,state; } Object;
typedef struct { int f0,f4,f8,fc,f10,f14,f18; char sub[4]; } S0207e8b8;
typedef struct { char gap[0x10b8]; int sizes[13]; int positions[13]; } OverlayData;
typedef struct { int f0; unsigned selection:3; unsigned rest:29; } Settings;
extern OverlayData data_ov022_021abae8;
extern char data_02104f4c[]; /* shared system work area; starts with Settings */
extern int data_02104f1c[];
extern Object data_ov022_021abaa0;
extern S0207e8b8 data_ov022_021ac330;
extern int data_ov022_021abac4[], data_ov022_021abab0[];
extern char data_ov022_021abaf8[], data_ov022_021abf14[];
typedef struct { short slots[13]; short count; } Record;
typedef struct { short count; short pad[13]; } Count;
extern const Record data_ov022_021ab8e4[];
extern const Count data_ov022_021ab8fe[];
/* Fill32's assembly definition lists no parameters but consumes r0-r2. */
extern void Fill32(u32, void *, u32);
extern void func_0207deb0(Object *, int, int);
extern void func_0200592c(void);
extern void func_0208d1e4(int);
extern void func_02094504(int, void *, u32);
extern int func_0208cc90(void);
extern void func_0207e8b8(S0207e8b8 *);
extern void func_02001a34(int);
extern void func_0207f884(int *);
extern void func_0207f85c(int *);
extern void func_0208da2c(int);
extern void func_0208d8c0(u16);
extern void func_0208d7ac(u16);
extern void func_0208c8cc(u32,u32,u32);
extern void func_02005bfc(int);
extern void func_0207f420(void);
extern int func_0207f138(void *,u16,u16,int);
extern void func_0208d138(u16);
extern void func_0208d030(u16);
extern void func_02005800(void (*callback)(void));
extern void func_ov022_021aa4a0(void);
extern int func_020b3870(int,int);
#define R16(a) (*(volatile u16 *)(a))
#define R32(a) (*(volatile u32 *)(a))
static inline void SetMainPlanes(int planes) {
    R32(0x04000000) = (R32(0x04000000) & ~0x1f00) | (planes << 8);
}
static inline void SetSubPlanes(int planes) {
    R32(0x04001000) = (R32(0x04001000) & ~0x1f00) | (planes << 8);
}
static inline void SetCharOffset(int offset) {
    R32(0x04000000) = (R32(0x04000000) & ~0x07000000) | (offset << 24);
}
static inline void SetScreenOffset(int offset) {
    R32(0x04000000) = (R32(0x04000000) & ~0x38000000) | (offset << 27);
}
static inline void SetMainBg0(int size, int color, int screen, int chars, int palette) {
    R16(0x04000008) = (u16)((R16(0x04000008) & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2) | (palette << 13));
}
static inline void SetSubBg0(int size, int color, int screen, int chars, int palette) {
    R16(0x04001008) = (u16)((R16(0x04001008) & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2) | (palette << 13));
}
static inline void SetSubBg1(int size, int color, int screen, int chars, int palette) {
    R16(0x0400100a) = (u16)((R16(0x0400100a) & 0x43) | (size << 14) | (color << 7) | (screen << 8) | (chars << 2) | (palette << 13));
}
static inline void SetMainObjMode(int mode) {
    R32(0x04000000) = (R32(0x04000000) & 0xffcfffef) | mode;
}
static inline void SetSubObjMode(int mode) {
    R32(0x04001000) = (R32(0x04001000) & 0xffcfffef) | mode;
}
int func_ov022_021aa758(void) {
    OverlayData *data = &data_ov022_021abae8;
    int i;
    int step;
    SetMainPlanes(0);
    SetSubPlanes(0);
    Fill32(0, data, 0x1154);
    func_0207deb0(&data_ov022_021abaa0, data_02104f1c[7], 4);
    func_0200592c();
    func_0208d1e4(0x1ff);
    func_02094504(0,(void *)0x06800000,0xa4000);
    func_0208cc90();
    func_0207e8b8(&data_ov022_021ac330);
    func_02001a34(12);
    func_0207f884(data_ov022_021abac4);
    func_0207f85c(data_ov022_021abab0);
    *(volatile u16 *)0x04000304 |= 0x8000;
    func_02094504(0x200,(void *)0x07000000,0x400);
    func_02094504(0,(void *)0x05000000,0x400);
    func_0208da2c(1);
    SetCharOffset(0);
    SetScreenOffset(0);
    func_0208d8c0(2);
    func_0208d7ac(0x60);
    func_0208c8cc(1,0,0);
    SetMainBg0(0, 1, 0x1e, 0, 1);
    SetMainObjMode(0x200010);
    func_02005bfc(1);
    func_0207f420();
    func_0207f138(data_ov022_021abaf8,0,0x80,0);
    func_02094504(0x200,(void *)0x07000400,0x400);
    func_02094504(0,(void *)0x05000400,0x400);
    func_0208d138(4);
    func_0208d030(0x80);
    SetSubBg0(0, 1, 0x1e, 0, 1);
    SetSubBg1(0, 1, 0x1f, 4, 1);
    func_02005bfc(2);
    SetSubObjMode(0x200010);
    func_0207f420();
    func_0207f138(data_ov022_021abf14,0,0x80,1);
    func_02005800(func_ov022_021aa4a0);
    step = func_020b3870(0x28000,data_ov022_021ab8fe[((Settings *)data_02104f4c)->selection].count);
    for (i = 0; i < 13; i++) {
        if (data_ov022_021ab8e4[((Settings *)data_02104f4c)->selection].slots[i] == -1)
            data->sizes[i] = 0;
        else
            data->sizes[i] = 0x1e000;
        data->positions[i] = step * i + 0x8c000;
    }
    return 1;
}
