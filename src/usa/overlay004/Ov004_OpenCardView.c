#include "../game/model_resources.h"
#include "../game/ov004_strings.h"
#include "ov004_card.h"

extern void *Ov000_LoadModel(const char *path);     /* loads a model */
#define ONE_THIRD_ROOT 0x93d                /* a vector of three of them has the length 1 */
#define MODEL_CULL 3                        /* nothing: both sides are drawn */
#define MODEL_LIGHTS 3
#define POLYGON_NO_DEPTH_TEST 0x800

static inline void SetBg1Priority(int priority) {
    REG_BG1CNT = (u16)((REG_BG1CNT & ~BGCNT_PRIORITY) | priority);
}

static inline void SetBg2Priority(int priority) {
    REG_BG2CNT = (u16)((REG_BG2CNT & ~BGCNT_PRIORITY) | priority);
}

static inline void SetBg1Control(int size, int colours, int map, int tiles) {
    REG_BG1CNT = (u16)((REG_BG1CNT & BGCNT_KEEP) | (size << 14) | (colours << 7) | BG_MAP(map) |
                       BG_TILES(tiles));
}

static inline void SetBg2Control(int size, int colours, int map, int tiles) {
    REG_BG2CNT = (u16)((REG_BG2CNT & BGCNT_KEEP) | (size << 14) | (colours << 7) | BG_MAP(map) |
                       BG_TILES(tiles));
}

/* The first model of a set: the word that its dictionary has for it is its place there. */
static inline G3dModel *GetFirstModel(ModelSet *set) {
    G3dDictEntries *entries =
        (G3dDictEntries *)((char *)&set->models + set->models.entriesOffset);

    return (G3dModel *)((char *)set + *(int *)entries->data);
}

/* Gives the upper screen to the 3D engine and the page with a card's text. */
void Ov004_OpenCardView(void) {
    u16 palette[16];
    void **file;
    void **model;

    Vram_ResetBgBanks();
    Vram_ResetObjBanks();
    Vram_ResetBgExtPaletteBanks();
    Vram_ResetObjExtPaletteBanks();
    Vram_ResetTextureBanks();
    Vram_ResetTexturePaletteBanks();
    GX_SetBankForBG(VRAM_E);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForTex(VRAM_A | VRAM_B);
    GX_SetBankForTexPltt(VRAM_F);
    GX_SetGraphicsMode(1, 0, 1);
    /* The 3D engine: toon shading, anti-aliasing and blending on, the alpha test off. Bits 12 and
     * 13 are flags that a 1 would clear. */
    REG_DISP3DCNT &= 0xffffcffd;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
    REG_DISP3DCNT &= 0xcffb;
    REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 8;
    REG_SWAP_BUFFERS = SWAP_W_BUFFER;
    REG_VIEWPORT = 0xbfff0000;          /* the whole screen */
    G3X_SetClearColor(0, 0, 0x7fff, 63, 0);
    NNS_FndInitAllocatorForExpHeap(&gOv004_Scene.allocator, gMemoryState.heap, 4);
    NNS_GfdInitFrmTexVramManager(2, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000, 1);
    OS_InitTick();
    NNS_G3dGlbInit();
    G3i_OrthoW_(0, FX(192), 0, FX(256), -FX(1024), FX(1024), FX(1024), 0,
        (int *)&gG3dGlobal_ProjectionMatrix);
    gG3dGlobal.flags &= ~GLB_PROJECTION_FLAGS;
    NNS_G3dGlbMaterialColorDiffAmb(0x7fff, 0x7fff, 1);
    NNS_G3dGlbMaterialColorSpecEmi(0x4210, 0, 0);
    NNS_G3dGlbLightVector(0, 0, 0, -FX(1));
    NNS_G3dGlbLightColor(0, 0x7fff);
    NNS_G3dGlbLightVector(1, ONE_THIRD_ROOT, -ONE_THIRD_ROOT, -ONE_THIRD_ROOT);
    NNS_G3dGlbLightColor(1, 0x318c);
    NNS_G3dGlbLightVector(2, -ONE_THIRD_ROOT, -ONE_THIRD_ROOT, -ONE_THIRD_ROOT);
    NNS_G3dGlbLightColor(2, 0x318c);
    G3d_SetDefaultPolygonAttributes(7, 0, 2, 0, 31, POLYGON_NO_DEPTH_TEST);
    NNS_G3dGlbFlushP();
    NNS_G3dGeFlushBuffer();

    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 2;
    file = &gOv004_Scene.cardModelFiles[0];
    *file = Ov000_LoadModel(gOv004_PathDetailBase);
    {
        ModelSet *set = NNS_G3dGetMdlSet(*file);

        model = &gOv004_Scene.cardModel;
        *model = GetFirstModel(set);
    }
    NNS_G3dRenderObjInit((struct G3dRenderObj *)gOv004_Scene.cardObject, *model);
    G3d_SetAllCullModes(*model, MODEL_CULL);
    G3d_SetAllLightMasks(*model, MODEL_LIGHTS);
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG0 | PLANE_BG1);
    Script_InitSingleSharedSlot();
    REG_SWAP_BUFFERS = SWAP_W_BUFFER;
    ScriptPlayer_Init();

    SetBg1Priority(0);
    SetBg1Control(0, 0, 14, 0);
    SetBg2Priority(0);
    SetBg2Control(0, 0, 15, 0);
    Palette_MakeGradient(palette, 0x3860, 0x779b);
    MIi_CpuCopyFast(palette, BG_PALETTE(15), PALETTE_SIZE);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    CardText_Init(LAYER_BG1, LAYER_BG2);
    CardText_SetVisible(1);
    Ov004_ShowCard(0);
}
