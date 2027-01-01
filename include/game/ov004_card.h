/* ov004_card.h: overlay 4, the card on the upper screen.
 *
 * The 3D engine draws a model of the frame and, on it, the picture of the card. The trade and the
 * scene for a new card turn it by making it narrower and wider again. */
#ifndef OV004_CARD_H_
#define OV004_CARD_H_

#include "game/script_shared.h"
#include "game/model_lookup.h"
#include "game/display_load.h"
#include "game/model_matrices.h"
#include "game/model_projection.h"
#include "game/model_globals.h"

#include "game/angle_tables.h"
#include "game/hw_registers.h"

#include "game/ov004_core.h"
#include <nitro/g3.h>
#include <nitro/os_time.h>
#include <nnsys/g3d_ge.h>
#include <nnsys/g3d_glb.h>
#include <nnsys/gfd.h>

#define SWAP_W_BUFFER 2             /* of SWAP_BUFFERS: the depth of a point is its w */

#include <nitro/vec.h>
typedef struct { int m[9]; } Mtx33;
struct G3dResFile;

/* Clear these flags when the projection or base transform changes. */
#define GLB_PROJECTION_FLAGS 0x50
#define GLB_BASE_FLAGS 0xa4
extern void G3d_SetBaseScale(const Vec3 *src);    /* they set the place and the size */
extern void G3d_SetBasePosition(const Vec3 *src);
extern void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha,
        int miscFlags);
extern void G3d_SetAllCullModes(struct G3dModel *model, int cull);       /* for all its materials */
extern void G3d_SetAllLightMasks(struct G3dModel *model, int lights);
extern void MTX_Identity33_(Mtx33 *matrix);
extern void NNS_G3dDraw(struct G3dRenderObj *object);
extern void NNS_G3dGlbLightColor(u32 light, u32 colour);
extern void NNS_G3dGlbLightVector(u32 light, int x, int y, int z);
extern void NNS_G3dGlbMaterialColorDiffAmb(int diffuse, int ambient, int isVertexColour);
extern void NNS_G3dGlbMaterialColorSpecEmi(int specular, int emission, int useTable);
extern void NNS_G3dRenderObjInit(struct G3dRenderObj *object, struct G3dModel *model);

/* Sine and cosine for 4096 steps; an angle has 65536. */
#define SIN(angle) gSinCosTable[((angle) >> 4) * 2]
/* How wide the card is while it turns: 0 is the edge, from 32 frames on the full width. */
#define TURN_FRAMES 32
#define CARD_WIDTH(frames) SIN((frames) << 9)

/* Main loads some files between two frames; the picture of the card is one of them. */
#include "game/script_load_request.h"
extern int Script_InitSingleSharedSlot(void);  /* starts that; Script_ClearSharedObjects ends it */
extern int Script_CountFrame(void);             /* once a frame */
#define SOUND_GOT_IT 0x5f
#define CARD_TEXTURE 0x10000
#define CARD_PALETTE 0x1000

/* Draws the frame of the card. */
static inline void DrawCardFrame(const Vec3 *scale, const Vec3 *position) {
    Mtx33 rotation;
    Vec3 cardPosition;
    Vec3 cardScale;

    cardScale = *scale;
    cardPosition = *position;
    MTX_Identity33_(&rotation);
    MI_Copy36B(&rotation, &gG3dGlobal_ModelRotation);
    gG3dGlobal.flags &= ~GLB_BASE_FLAGS;
    G3d_SetBaseScale(&cardScale);
    G3d_SetBasePosition(&cardPosition);
    NNS_G3dGlbFlushP();
    NNS_G3dDraw((struct G3dRenderObj *)gOv004_Scene.cardObject);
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

/* The cards of the trade on the touch screen, in pixels: two rows, or the two chosen ones. */
#define TRADE_CARDS_X 15
#define TRADE_CARD_STEP 23
#define TRADE_CARD_WIDTH 20
#define TRADE_CARD_HEIGHT 26
#define TRADE_CHOSEN_X 118
#define TRADE_TOP_THEIRS 37
#define TRADE_TOP_OWN 106
#define TRADE_ROW_TOP(player) ((player) != PLAYER_SELF ? TRADE_TOP_THEIRS : TRADE_TOP_OWN)

/* The waves beside the two consoles, on BG3: 4 by 4 tiles, three pictures and the map itself. */
#define WAVES_LEFT MAP_AT(11, 3)
#define WAVES_RIGHT MAP_AT(17, 3)

#endif
