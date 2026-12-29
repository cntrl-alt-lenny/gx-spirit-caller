/* game/object3d.h: 3D objects, their animations, and the video memory for their textures.
 *
 * Object3d_Init makes room for a number of objects. A model file is a set of tables;
 * Object3d_CreateModel copies them to memory, and Object3d_Create copies the resulting Model to the
 * start of a free object. Object3d_Update moves the animations on by one frame, Object3d_Draw draws
 * the objects for each of the two views. Textures and palettes wait in a queue until
 * TextureVram_ProcessUpload copies them to video memory. Objects that use the same source share
 * one block there, unless it is marked notShared.
 *
 * Positions and scales have 12 fraction bits, 0x10000 is a full turn. */
#ifndef GAME_OBJECT3D_H_
#define GAME_OBJECT3D_H_

#include "game/types.h"
#include "memory.h"
#include "game/matrix44.h"
#include "game/model_palette.h"

/* The matrix stack of the 3D engine. */
#define REG_MTX_MODE (*(volatile int *)0x04000440)
#define REG_MTX_STORE (*(volatile int *)0x0400044c)
#define REG_MTX_IDENTITY (*(volatile int *)0x04000454)
enum { MTX_MODE_POSITION = 1, MTX_MODE_POSITION_VECTOR = 2, MTX_MODE_TEXTURE = 3 };

#define SCALE_ONE 0x1000

/* Three rows of three, then the translation. */
typedef struct Matrix43 {
    int m[12];
} Matrix43;                         /* 0x30 bytes */

/* The parts of a model */

typedef struct {
    char pad00[0x40];
    s8 lights[4];                   /* 0x40: not 0 when the light is on */
    s8 cull;                        /* as in the polygon attributes */
    s8 alpha;                       /* 0 to 31 */
    /* 1 in the first material: the alpha of all starts at 0 (a colour animation sets it again) */
    s8 drawAlphaZero;
    s8 palette, texture;            /* index, -1 for none */
    s8 wrapS, wrapT;                /* 0 clamp, 1 repeat, 2 repeat and flip */
    s8 diffuse[3], ambient[3], specular[3], emission[3];        /* 0x4b: red, green, blue */
    s8 pad57;
} ModelMaterial;                    /* 0x58 bytes */

typedef struct DisplayList {
    union {
        u32 commandOffset;          /* from the start of the model file */
        u32 *commands;              /* after Object3d_CopyDisplayLists */
    };
    u32 size;                       /* bytes */
} DisplayList;                     /* 8 bytes */

/* Object3d_SampleNodeTransform writes the last nine values of such a node for one frame. */
typedef struct {
    char pad00[0x41];
    s8 child, sibling;              /* index of a node, -1 for none */
    s8 visible;
    short drawCount;                /* pairs in Model.drawIndices */
    short firstDraw;                /* 0x46 */
    int scaleX, scaleY, scaleZ;
    u16 rotationX, rotationY, rotationZ;    /* 0x54 */
    short pad5a;
    int x, y, z;                    /* 0x5c */
} ModelNode;                        /* 0x68 bytes */
#define NO_NODE (-1)

/* Textures of this format have a second block of data in another part of video memory. */
#define TEXTURE_FORMAT_COMPRESSED 5
typedef struct {
    s8 format;
    char pad01[3];
    short width, height;            /* 0x4: pixels */
    const void *pixels;             /* 0x8: in the model file */
    int pixelBytes;
    const void *extra;              /* 0x10: the second block */
    int extraBytes;
    u32 address;                    /* 0x18: in video memory, -1 before it has a place */
    int opaque;                     /* 0x1c: colour 0 is not transparent */
} ModelTexture;                     /* 0x20 bytes */

/* The same two in a model file, where offsets count from its start. */
typedef struct {
    int format;
    short width, height;
    int pixelOffset;                /* 0x8 */
    int pixelBytes;
    int extraOffset;                /* 0x10 */
    int extraBytes;
    int opaque;                     /* 0x18 */
    int unk1c;
} FileTexture;                      /* 0x20 bytes */
typedef struct FilePalette {
    int offset;
    int size;
} FilePalette;                     /* 8 bytes */

typedef struct Model {
    ModelMaterial *materials;
    DisplayList *displayLists;
    ModelNode *nodes;
    int *matrixNodes;               /* 0xc: the node whose matrix has this number */
    /* Two for each number, position and direction. Only for a model with more matrices than the
     * stack of the hardware can hold; the others use the stack. */
    Matrix43 *matrices;             /* 0x10 */
    s8 *drawIndices;                /* pairs: a material and a display list */
    ModelTexture *textures;         /* 0x18 */
    ModelPalette *palettes;
    int matrixCount;                /* 0x20 */
    int textureCount, paletteCount;
    int unk2c;
    /* 0x30: above 0, the first nine values of the position matrices (not the translation) are
     * shifted left by this */
    int scaleShift;
} Model;                            /* 0x34 bytes */
#define MATRIX_STACK_SIZE 31

/* Animations. Each file has one track for each node or material. Curves, keys and values stay in
 * the file. */

/* Where the nine curves of a node are: the step is how far a frame goes, and period and start
 * count values. */
typedef struct {
    u16 step, period, start;
} NodeCurve;
typedef struct {
    u16 unk00;
    NodeCurve scale[3], rotation[3], translation[3];
} NodeTrack;                        /* 0x38 bytes */
typedef struct NodeAnimation {
    int frameCount;
    int *scales, *rotations, *translations;
    int unk10;
    NodeTrack *tracks;              /* 0x14 */
} NodeAnimation;                    /* 0x18 bytes */

/* The texture matrix of a material: translation (2), scale (2) and rotation in degrees. */
#define MATRIX_CURVES 5
typedef struct {
    int keyCount;
    int unk4;                       /* not set */
    float *values;
    u16 *durations;                 /* frames, one for each key */
} MatrixCurve;                      /* 0x10 bytes */
typedef struct {
    int active;
    u16 unk4, unk6;
    MatrixCurve **curves;
} MatrixTrack;                      /* 0xc bytes */
typedef struct MatrixTracks {
    int count;
    MatrixTrack **tracks;
} MatrixTracks;                    /* 8 bytes */

/* The colours of a material in the order of ModelMaterial, then its alpha. */
#define COLOUR_CURVES 13
typedef struct {
    u16 count;
    u16 duration;                   /* frames for each value */
    u8 *values;
} ColourCurve;                      /* 8 bytes */
typedef struct {
    int active;
    int unk4;
    u16 unk8, unkA;
    ColourCurve **curves;           /* 0xc */
} ColourTrack;                      /* 0x10 bytes */
typedef struct ColourTracks {
    int count;
    ColourTrack **tracks;
} ColourTracks;                     /* 8 bytes */

typedef struct {
    int active;
    u16 keyCount, frameCount;
    u8 *textures, *palettes;        /* indices, one of each for a key */
    u16 *frames;                    /* 0x10: where each key begins */
} TextureTrack;                     /* 0x14 bytes */
typedef struct TextureTracks {
    int count;
    TextureTrack **tracks;
} TextureTracks;                    /* 8 bytes */

typedef struct {
    int active;
    u16 keyCount, frameCount;
    u8 *visible;
    u16 *frames;                    /* 0xc: where each key begins */
} VisibilityTrack;                  /* 0x10 bytes */
typedef struct VisibilityTracks {
    int count;
    VisibilityTrack **tracks;
} VisibilityTracks;                 /* 8 bytes */

/* Objects */

/* What a texture or palette of the model is replaced by. */
typedef struct {
    ModelTexture texture;
    int index;                      /* of the texture in the model, -1 for a free entry */
} TextureOverride;                  /* 0x24 bytes */
typedef struct {
    ModelPalette palette;           /* only the address is used */
    int index;
} PaletteOverride;                  /* 0x10 bytes */
#define OVERRIDE_COUNT 8

typedef struct Object3d Object3d;
struct Object3d {
    Model model;
    int x, y, z;                    /* 0x34 */
    u16 rotationX, rotationY, rotationZ;    /* 0x40 */
    short pad46;
    int scaleX, scaleY, scaleZ;     /* 0x48 */
    void (*draw)(Object3d *object, int node);       /* 0x54: Object3d_DrawNode */
    int (*free)(Object3d *object);  /* 0x58: Object3d_FreeResources */
    Object3d *freeArgument;         /* 0x5c: the object itself */
    u32 used : 1;                   /* 0x60 */
    u32 uploading : 1;              /* not drawn before its textures are in video memory */
    u32 ready : 1;                  /* cleared when the object is given up */
    u32 removing : 1;               /* Object3d_ProcessRemoval frees it */
    u32 useNodeMask : 1;
    u32 drawAlphaZero : 1;          /* the alpha of all materials starts at 0 */
    u32 scaleAlpha : 1;             /* for the materials in alphaScaleMask */
    u32 useLightMask : 1;
    u32 depthUpdate : 1, unk60_9 : 1;   /* bits 11 and 15 of the polygon attributes */
    u32 transparentZero : 1;        /* colour 0 of all textures is transparent */
    u32 ownCull : 1;
    u32 rotateXFirst : 1;           /* the order X, Y, Z instead of Z, Y, X */
    u32 ownDiffuse : 1, ownAmbient : 1, ownSpecular : 1, ownEmission : 1;
    u32 lightMask : 4;              /* bit 17 */
    u32 removalFrames : 4;          /* bit 21: since removing was set */
    u32 uploadCount : 5;            /* bit 25: entries in the upload queue */
    u32 cull : 2;
    u16 ownColours[4];              /* 0x64: diffuse, ambient, specular, emission */
    /* 0x6c: nodes to draw, with useNodeMask; an active visibility animation overrides it */
    u32 nodeMask;
    u32 materialMask;               /* materials to draw */
    u32 alphaScaleMask;
    u32 zeroAlphaMask;              /* 0x78: materials whose alpha starts at 0 */
    union {
        u32 flags7c;
        struct {
            u32 alpha : 5;          /* 0x7c: for scaleAlpha, 31 changes nothing */
            u32 polygonId : 6, unk7c_11 : 5;
            u32 polygonMode : 5;
            u32 view : 4;           /* bit 21: the view it is drawn in */
            u32 billboard : 1;      /* turned to the camera with gScriptCameraMatrix */
            u32 textureMovePending : 1, paletteMovePending : 1;
            u32 paletteAdjusted : 1;        /* Object3d_UploadAdjustedPalette has work */
            u32 autoPolygonId : 1;
            u32 useAmbientInLists : 1;      /* writes the ambient colour into display lists */
            u32 useMaterialLights : 1;
        };
    };
    NodeAnimation *nodeAnimation;   /* 0x80 */
    s32 nodeAnimationOn : 1;        /* 0x84 */
    s32 nodesForward : 1, nodesBackward : 1;
    s32 nodesStepForward : 1, nodesStepBackward : 1;        /* one frame, then it stops */
    s32 nodesLoop : 1;
    s32 nodeFrame : 16, : 10;
    MatrixTracks *matrixTracks;     /* 0x88 */
    void *matrixStates;             /* 0x18 bytes for each track */
    ColourTracks *colourTracks;     /* 0x90 */
    void *colourStates;             /* 0x38 bytes for each track */
    TextureTracks *textureTracks;   /* 0x98 */
    int textureTracksOn;            /* 1: textureTracks are used */
    void *textureStates;            /* 0xa0: 8 bytes for each track */
    VisibilityTracks *visibilityTracks;
    void *visibilityStates;         /* 0xa8: 8 bytes for each track */
    char padac[0x10];
    TextureOverride textureOverrides[OVERRIDE_COUNT];       /* 0xbc */
    PaletteOverride paletteOverrides[OVERRIDE_COUNT];       /* 0x1dc */
    u32 newTextureAddress;          /* 0x25c: with textureMovePending */
    int movedTexture;
    u32 newPaletteAddress;          /* 0x264: with paletteMovePending */
    int movedPalette;
    u32 textureSkipMask;            /* 0x26c: textures that do not go to video memory */
    u32 paletteSkipMask;
    u16 *paletteBackup;             /* 0x274: the colours before Object3d_AdjustPaletteBrightness */
    int adjustedPalette;
    Object3d *parent;               /* 0x27c: lends its textures and palettes; hides this one too */
    Matrix44 **textureMatrices;     /* 0x280: 32 matrix pointers, one for each material */
};                                  /* 0x284 bytes */

typedef struct {
    u16 firstPolygonId;             /* for autoPolygonId */
    u16 usedPolygonIds;             /* starts again with every frame */
    u16 ambientColour;              /* of the material that was applied last */
    u16 polygonIdCount;             /* 0x6 */
    u32 textureSkipMask;            /* for the next new object */
    int count;                      /* 0xc */
    u32 paletteSkipMask;            /* for the next new object */
    Object3d *objects;              /* 0x14 */
} Object3dState;                    /* 0x18 bytes */
extern Object3dState gObject3dState;

/* Views. The first one has a camera (Script_ApplyCamera), the second one is flat. */
enum { VIEW_CAMERA, VIEW_FLAT, VIEW_COUNT };
typedef struct Object3dView Object3dView;
struct Object3dView {
    Matrix43 position, direction;
    int eyeX, eyeY, eyeZ;           /* 0x60 */
    int targetX, targetY, targetZ;
    int upX, upY, upZ;              /* 0x78 */
    int unk84, unk88, unk8c;
    int unk90;
    u16 unk94, unk96, unk98, unk9a;
    int unk9c;                      /* 0x9c */
    float unkA0;                    /* 25 at first, 30 from Script_ApplyCamera */
    char pada4[4];
    int enabled;                    /* 0xa8 */
    void (*prepare)(Object3dView *view);    /* called by Object3d_SetOrthographicView */
    int (*update)(Object3dView *view);      /* 0xb0: called before the objects are drawn */
    int kind;                       /* 0xb4: VIEW_CAMERA or VIEW_FLAT */
};                                  /* 0xb8 bytes */
extern Object3dView gObject3dViews[VIEW_COUNT];

extern Matrix43 gScriptCameraMatrix;      /* turns a billboard to the camera */
extern Matrix43 gObject3dScratchMatrix;      /* a scratch matrix for the nodes */
extern ModelNode gObject3dSampledTransform;     /* the sampled transform of an animated node */
/* The matrices of each node. The first pair has the node's own transform in it, the second pair is
 * as it was before, for the sibling. */
#define NODE_MATRICES 128
extern Matrix43 gObject3dNodeVectorMatrices[NODE_MATRICES];       /* direction */
extern Matrix43 gObject3dNodeMatrices[NODE_MATRICES];       /* position */
extern Matrix43 gObject3d_IncomingNodeMatrices[NODE_MATRICES];       /* direction, for the sibling */
extern Matrix43 gObject3dSavedPositionMatrices[NODE_MATRICES];       /* position, for the sibling */

/* Texture memory. The blocks of a list are in the order of their addresses. */

typedef struct VramBlock VramBlock;
struct VramBlock {
    VramBlock *next, *prev;
    const void *source;             /* ModelTexture.pixels or ModelPalette.colours */
    u32 used : 1;                   /* 0xc */
    u32 locked : 1;                 /* stays when nobody uses it */
    u32 notShared : 1;              /* is not found for other objects */
    u32 users : 9;
    u32 address : 20;
    u32 size;                       /* 0x10 */
};                                  /* 0x14 bytes */

typedef struct {
    u32 start, end;
} VramRange;

typedef struct {
    void *item;                     /* a ModelTexture or a ModelPalette */
    int kind;                       /* VRAM_KIND_... */
    Object3d *object;               /* 0 when it was removed in the meantime */
    u32 useExistingAddress : 1;
    u32 offset : 22;
    u32 unused : 6;
    u32 clearMove : 1;
    u32 compressedExtra : 1;
    u32 acquire : 1;
    const void *source;
    u32 size;
} VramUpload;                       /* 0x18 bytes */

enum { VRAM_KIND_TEXTURE, VRAM_KIND_PALETTE };
typedef struct {
    VramBlock blocks[5][64];
    VramBlock *textures[3];         /* 0x1900: one list for each range */
    VramBlock *compressed;
    VramBlock *palettes;            /* 0x1910 */
    u32 rangeCount;
    VramRange ranges[3];            /* 0x1918 */
    VramRange paletteRange;         /* 0x1930 */
    VramRange compressedRange;
    VramUpload uploads[256];        /* 0x1940 */
    u16 firstUpload, nextUpload, uploadCount;       /* 0x3140 */
    u16 pad3146;
} TextureVram;                      /* 0x3148 bytes */
extern TextureVram gTextureVram;

extern void Object3d_InitFade(void);
extern void Object3d_UpdateFade(void);
extern Object3d *Object3d_FindFree(void);
extern Object3d *Object3d_Activate(Object3d *object);
extern Object3d *Object3d_CreateChild(Model *model, Object3d *parent);
extern int Object3d_FreeModelArrays(Model *model);
extern int Object3d_InitTextureEntries(ModelTexture *dst, FileTexture *src, int base,
    unsigned int count);
extern int Object3d_InitPaletteEntries(ModelPalette *dst, FilePalette *src, int base,
    unsigned int count);
extern void Object3d_TransformNodes(Object3d *object, int nodeIndex, Matrix43 *position,
    Matrix43 *direction);
extern void Object3d_TransformAnimatedNodes(Object3d *object, int nodeIndex, Matrix43 *position,
    Matrix43 *direction);
extern void Object3d_SampleNodeTransform(Object3d *object, int index, int frame, ModelNode *out);

extern Object3dView *Object3d_GetView(int index);
extern int Object3d_SetOrthographicView(Object3dView *view);

/* Those with an int * take the twelve values of a Matrix43. */
extern void Object3d_SetIdentityMatrix(int *matrix);
extern int Object3d_SetTextureMatrixOverride(Object3d *object, int index, Matrix44 *matrix);
extern void Object3d_CopyMatrix(Matrix43 *src, Matrix43 *dst);
extern void Object3d_MultiplyMatrices(Matrix43 *a, Matrix43 *b, Matrix43 *dst);
extern void Object3d_ShiftMatrixBasis(int *matrix, int shift);
extern void Object3d_MakeScaleMatrix(Matrix43 *matrix, int x, int y, int z);
extern void Object3d_MakeTranslationMatrix(Matrix43 *matrix, int x, int y, int z);
extern void Object3d_MakeRotationX(int *matrix, int angle);
extern void Object3d_MakeRotationY(int *matrix, int angle);
extern void Object3d_MakeRotationZ(int *matrix, int angle);

extern VramBlock *TextureVram_InsertByAddress(VramBlock *block, VramBlock *after);
extern VramBlock *TextureVram_FindTextureBySource(ModelTexture *texture);
extern VramBlock *TextureVram_FindPaletteBySource(ModelPalette *palette);
extern VramBlock *TextureVram_FindPaletteByAddress(ModelPalette *palette);
extern int TextureVram_ReleaseBlock(void *item, VramBlock *block, int kind);

#endif /* GAME_OBJECT3D_H_ */
