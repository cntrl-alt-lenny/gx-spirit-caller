/* ov004_card.h: overlay 4, the card on the upper screen.
 *
 * The 3D engine draws a model of the frame and, on it, the picture of the card. The trade and the
 * scene for a new card turn it by making it narrower and wider again. */
#ifndef OV004_CARD_H_
#define OV004_CARD_H_

#include "../game/ov004_core.h"
#include <nitro/g3.h>
#include <nitro/os_time.h>
#include <nnsys/g3d_ge.h>
#include <nnsys/g3d_glb.h>
#include <nnsys/gfd.h>

#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)
#define SWAP_W_BUFFER 2                     /* the depth of a point is its w */

typedef struct { u32 x, y, z; } Vec3;
typedef struct { int m[9]; } Mtx33;
typedef struct CardDrawState CardDrawState;
typedef struct CardModel CardModel;

/* The global state of the 3D library, and two of its members. */
extern struct {
    char pad00[0xfc];
    u32 flags;                              /* what has been sent to the engine */
} gG3dGlobal;
extern int gG3dGlobal_ProjectionMatrix[];                 /* the projection */
extern Mtx33 gG3dGlobal_ModelRotation;                 /* the rotation of the model */
#define GLB_PROJECTION_FLAGS 0x50
#define GLB_BASE_FLAGS 0xa4
extern void G3d_SetBaseScale(const Vec3 *src);    /* they set the place and the size */
extern void G3d_SetBasePosition(const Vec3 *src);
extern void SetPackedField9C(int lights, int polygonMode, int cull, int polygonId, int alpha,
        int miscFlags);
extern void G3d_SetAllCullModes(CardModel *model, int cull);       /* for all its materials */
extern void G3d_SetAllLightMasks(CardModel *model, int lights);
extern void G3d_ResetDrawingState(void);                    /* resets the geometry engine */
extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale,
    int load, int *out);
extern void MTX_Identity33_(Mtx33 *matrix);
extern void NNS_G3dDraw(CardDrawState *object);
extern void NNS_G3dGlbLightColor(u32 light, u32 colour);
extern void NNS_G3dGlbLightVector(u32 light, int x, int y, int z);
extern void NNS_G3dGlbMaterialColorDiffAmb(int diffuse, int ambient, int isVertexColour);
extern void NNS_G3dGlbMaterialColorSpecEmi(int specular, int emission, int useTable);
extern void *NNS_G3dGetMdlSet(void *file);
extern void NNS_G3dRenderObjInit(void *object, CardModel *model);

/* Sine and cosine for 4096 steps; an angle has 65536. */
extern short gSinCosTable[];
#define SIN(angle) gSinCosTable[((angle) >> 4) * 2]
/* How wide the card is while it turns: 0 is the edge, from 32 frames on the full width. */
#define TURN_FRAMES 32
#define CARD_WIDTH(frames) SIN((frames) << 9)

/* Main loads some files between two frames; the picture of the card is one of them. */
typedef struct {
    int kind;
    char path[0x20];
    int textureOffset, paletteOffset;
    char unk2c[0x10];
} PictureRequest;                           /* 0x3c bytes */
extern int LoadQueue_AddOrReplace(PictureRequest *entry);
extern int Script_InitSingleSharedSlot(void);             /* starts that */
extern void Script_ClearSharedObjects(void);            /* ends it */
extern int Script_CountFrame(void);             /* once a frame */
extern int Script_ReturnOneStub(void);             /* does nothing */
#define SOUND_GOT_IT 0x5f
#define CARD_TEXTURE 0x10000
#define CARD_PALETTE 0x1000

/* Draws the frame of the card. */
static inline void DrawCardFrame(const Vec3 *position, const Vec3 *scale) {
    Mtx33 rotation;
    Vec3 cardScale;
    Vec3 cardPosition;

    cardPosition = *position;
    cardScale = *scale;
    MTX_Identity33_(&rotation);
    MI_Copy36B(&rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~GLB_BASE_FLAGS;
    G3d_SetBaseScale(&cardPosition);
    G3d_SetBasePosition(&cardScale);
    NNS_G3dGlbFlushP();
    NNS_G3dDraw((CardDrawState *)gOv004_Scene.cardObject);
}

/* The strength of the signal, in the corner of BG1. */
#define SIGNAL_TILE(strength) (((strength) * 4 + 1) | MAP_PALETTE(5))
static inline void DrawSignal(void) {
    u16 *map = G2_GetBG1ScrPtr();
    int tile = SIGNAL_TILE(Wireless_GetLinkLevel());

    map[MAP_AT(30, 0)] = tile;
    map[MAP_AT(31, 0)] = tile + 1;
    map[MAP_AT(30, 1)] = tile + 2;
    map[MAP_AT(31, 1)] = tile + 3;
}

/* The waves beside the two consoles, on BG3: 4 by 4 tiles, three pictures and the map itself. */
#define WAVES_LEFT MAP_AT(11, 3)
#define WAVES_RIGHT MAP_AT(17, 3)

#endif
