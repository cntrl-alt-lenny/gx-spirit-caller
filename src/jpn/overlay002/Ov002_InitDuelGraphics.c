#include <nitro/gx.h>
#include <nitro/mi.h>
#include <nnsys/g2d.h>

typedef unsigned int u32;
typedef unsigned short u16;
extern void G2x_SetPlaneBrightness(volatile u16 *, int, int);
extern void Screen_Reset(void);
extern int GX_DisableBankForLCDC(void);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern int NNS_G2dGetNewOamManagerInstance(void *manager, u16 first, u16 count, u16 firstMatrix,
        u16 matrixCount,
        int engine);
extern void Text_LoadHalfWidthFonts(int mask);
extern void Text_SetLanguage(int language);
struct CardFiles;
extern int CardData_SetWork(struct CardFiles *files);
extern void CardData_Load(int language);
struct MonsterPictures;
extern void MonsterPicture_SetWork(struct MonsterPictures *files);
extern void MonsterPicture_LoadIndex(void);
extern int ScriptPlayer_Init(void);
extern int ScriptPlayer_SetOption(int option, int value);
extern int ScriptPlayer_SetObjectLimit(int type, int count);
extern void Object3d_Init(int count);
extern int TextureVram_Init(u16 textureBanks, u16 paletteBanks, u32 compressedEnd,
        u32 compressedStart, u32 paletteStart);
extern void VBlank_SetCallback(void (*callback)(void));
extern void Card_ClearNewMarks(void);
extern void Ov002_ApplyDuelTransformsOnVBlank(void);
extern char gOv002_DuelSpriteOamManager[], gOv002_BoardOamManager[];
extern struct CardFiles gOv002_CardDataWork;
extern struct MonsterPictures gOv002_MonsterPictureWork;
extern struct { u32 unused; u32 language : 3; } gSave;

int Ov002_InitDuelGraphics(void) {
    *(volatile u16 *)0x04000304 |= 0x8000;
    G2x_SetPlaneBrightness((volatile u16 *)0x04000050, 0x3f, -16);
    G2x_SetPlaneBrightness((volatile u16 *)0x04001050, 0x3f, -16);
    MIi_CpuClearFast(0xc0, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(0xc0, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    Screen_Reset();
    GX_SetBankForLCDC(0x1ff);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    GX_DisableBankForLCDC();
    GX_SetBankForTex(3);
    GX_SetBankForTexPltt(0x10);
    GX_SetGraphicsMode(1, 0, 1);
    *(volatile u32 *)0x04000540 = 2;
    *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | 0x100;
    *(volatile u16 *)0x04000008 = (*(volatile u16 *)0x04000008 & ~3) | 2;
    GX_DispOn();
    GX_SetBankForSubBG(4);
    GX_SetBankForSubOBJ(8);
    GX_SetBankForSubBGExtPltt(0x80);
    GX_SetBankForSubOBJExtPltt(0x100);
    GXS_SetGraphicsMode(0);
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & ~0x1f00) | 0x1000;
    *(volatile u32 *)0x04001000 = (*(volatile u32 *)0x04001000 & 0xffcfffef) | 0x200010;
    Layer_SetSpriteMapping(9, 2);
    *(volatile u32 *)0x04001000 |= 0x10000;
    NNS_G2dInitOamManagerModule();
    NNS_G2dGetNewOamManagerInstance(gOv002_DuelSpriteOamManager, 0, 0x80, 0, 0x20, 0);
    NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager, 0, 0x80, 0, 0x20, 1);
    Text_LoadHalfWidthFonts(0x24);
    Text_SetLanguage(gSave.language);
    CardData_SetWork(&gOv002_CardDataWork);
    CardData_Load(gSave.language);
    MonsterPicture_SetWork(&gOv002_MonsterPictureWork);
    MonsterPicture_LoadIndex();
    ScriptPlayer_Init();
    ScriptPlayer_SetOption(2, 1);
    ScriptPlayer_SetObjectLimit(3, 112);
    Object3d_Init(112);
    TextureVram_Init(3, 0x10, 0x18000, 0, 0x3000);
    VBlank_SetCallback(Ov002_ApplyDuelTransformsOnVBlank);
    Card_ClearNewMarks();
    return 1;
}
