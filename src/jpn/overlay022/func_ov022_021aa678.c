typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { void *vtable; int a,b,state; } Object;
typedef struct { int f0,f4,f8,fc,f10,f14,f18; char sub[4]; } S0207e8b8;
typedef struct { char gap[0x10b8]; int sizes[13]; int positions[13]; } OverlayData;
typedef struct { int f0; unsigned selection:3; unsigned rest:29; } Settings;
extern OverlayData gOv022_GameOver;
extern char gSave[]; /* shared system work area; starts with Settings */
extern int gMemoryState[];
extern Object gOv022_Allocator;
extern S0207e8b8 gOv022_UnusedControl;
extern int gOv022_ImageProxy[], gOv022_PaletteProxy[];
extern char gOv022_UpperSprites[], gOv022_LowerSprites[];
typedef struct { short slots[13]; short count; } Record;
typedef struct { short count; short pad[13]; } Count;
extern const Record gOv022_Messages[];
extern const Count gOv022_MessageLengths[];
/* Fill32's assembly definition lists no parameters but consumes r0-r2. */
extern void Fill32(u32, void *, u32);
extern void NNS_FndInitAllocatorForExpHeap(Object *, int, int);
extern void Screen_Reset(void);
extern void GX_SetBankForLCDC(int);
extern void MIi_CpuClearFast(int, void *, u32);
extern int GX_DisableBankForLCDC(void);
extern void NNS_G2dInitAnimCtrl(S0207e8b8 *);
extern void Text_LoadHalfWidthFonts(int);
extern void NNS_G2dInitImageProxy(int *);
extern void NNS_G2dInitImagePaletteProxy(int *);
extern void GX_SetBankForBG(int);
extern void GX_SetBankForOBJ(int);
extern void GX_SetBankForBGExtPltt(int);
extern void GX_SetGraphicsMode(u32,u32,u32);
extern void SpriteList_Create(int);
extern void NNS_G2dInitOamManagerModule(void);
extern int G2d_ReserveSpriteSlots(void *,u16,u16,int);
extern void GX_SetBankForSubBG(int);
extern void GX_SetBankForSubBGExtPltt(int);
extern void VBlank_SetCallback(void (*callback)(void));
extern void Ov022_VBlank(void);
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
int Ov022_InitGameOver(void) {
    OverlayData *data = &gOv022_GameOver;
    int i;
    int step;
    SetMainPlanes(0);
    SetSubPlanes(0);
    Fill32(0, data, 0x1154);
    NNS_FndInitAllocatorForExpHeap(&gOv022_Allocator, gMemoryState[7], 4);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
    GX_DisableBankForLCDC();
    NNS_G2dInitAnimCtrl(&gOv022_UnusedControl);
    Text_LoadHalfWidthFonts(12);
    NNS_G2dInitImageProxy(gOv022_ImageProxy);
    NNS_G2dInitImagePaletteProxy(gOv022_PaletteProxy);
    *(volatile u16 *)0x04000304 |= 0x8000;
    MIi_CpuClearFast(0x200,(void *)0x07000000,0x400);
    MIi_CpuClearFast(0,(void *)0x05000000,0x400);
    GX_SetBankForBG(1);
    SetCharOffset(0);
    SetScreenOffset(0);
    GX_SetBankForOBJ(2);
    GX_SetBankForBGExtPltt(0x60);
    GX_SetGraphicsMode(1,0,0);
    SetMainBg0(0, 1, 0x1e, 0, 1);
    SetMainObjMode(0x200010);
    SpriteList_Create(1);
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(gOv022_UpperSprites,0,0x80,0);
    MIi_CpuClearFast(0x200,(void *)0x07000400,0x400);
    MIi_CpuClearFast(0,(void *)0x05000400,0x400);
    GX_SetBankForSubBG(4);
    GX_SetBankForSubBGExtPltt(0x80);
    SetSubBg0(0, 1, 0x1e, 0, 1);
    SetSubBg1(0, 1, 0x1f, 4, 1);
    SpriteList_Create(2);
    SetSubObjMode(0x200010);
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(gOv022_LowerSprites,0,0x80,1);
    VBlank_SetCallback(Ov022_VBlank);
    step = 0x28000 / gOv022_MessageLengths[((Settings *)gSave)->selection].count;
    for (i = 0; i < 13; i++) {
        if (gOv022_Messages[((Settings *)gSave)->selection].slots[i] == -1)
            data->sizes[i] = 0;
        else
            data->sizes[i] = 0x1e000;
        data->positions[i] = step * i + 0x8c000;
    }
    return 1;
}
