/* game/script_objects.h: what a script of the script player drives: camera, models, backgrounds,
 * sprites and screen effects. */
#ifndef GAME_SCRIPT_OBJECTS_H_
#define GAME_SCRIPT_OBJECTS_H_

#include "scene2d.h"
#include "script_state.h"
#include "game/script_mesh.h"
#include "object3d.h"

/* A command word: the number in the top byte, then how to read the operands, then the first one. */
#define COMMAND(word) ((word) >> 24)
#define OPERAND_MODE(word) (((word) >> 16) & 0xff)
#define FIRST_MODE(word) (((word) >> 20) & 15)      /* where two operands have their own mode */
#define SECOND_MODE(word) (((word) >> 16) & 15)
#define SCRIPT_KEEP ((int)0x80000000)     /* a command operand: leave the value of the data */

/* SECOND_MODE of command 0x4e, which gives a model, background or sprite its file: where the name
 * is taken from. */
enum { NAME_IN_COMMAND, NAME_FROM_LIST, NAME_FROM_PATHS };

/* SECOND_MODE of a motion command (Script_RunMotionCommand): wait until the value is there, start
 * the move and go on, or stop it. */
enum { SC_BLOCK, SC_ASYNC, SC_CANCEL };

typedef struct ScriptVec {
    int x, y, z;
} ScriptVec;

/* A value moving to a target over some frames. */
typedef struct ScriptMotion {
    ScriptVec from;                 /* the value when the move was set up */
    short slot;                     /* in gScriptShared.items, -1: none */
    signed char kind;               /* MOTION_*: the function that gives the values between */
    union {
        u8 flags;                   /* the byte of active, where its address is kept */
        u8 active : 1;
    };
} ScriptMotion;                     /* 0x10 bytes */
enum { MOTION_TO_TARGET, MOTION_SHAKE };      /* a shake dies down to zero */

enum { SCRIPT_CAMERA_MOTIONS = 3 };

typedef struct ScriptCamera {
    ScriptObjectState state;
    ScriptVec eye, target, up;      /* 0x68 */
    ScriptVec shake;                /* 0x8c */
    union {
        ScriptMotion motions[SCRIPT_CAMERA_MOTIONS];        /* 0x98 */
        struct {
            ScriptMotion eyeMotion, targetMotion, shakeMotion;
        };
    };
    short priority;                 /* 0xc8: of BG0, which shows the 3D picture */
    short clearAlpha;               /* 0xca */
    u16 clearColour;                /* 0xcc */
    u16 active : 1, visible : 1;    /* 0xce */
} ScriptCamera;                     /* 0xd0 bytes */

/* The four lights of the 3D engine. */
typedef struct { short x, y, z; } ScriptLightDirection;

typedef struct {
    union {
        ScriptLightDirection direction;
        struct { short x, y, z; };
    };
    u16 colour;
} ScriptLight;

typedef struct ScriptLightSet {
    ScriptObjectState state;
    ScriptLight lights[4];                    /* 0x68 */
} ScriptLightSet;                   /* 0x88 bytes */

/* A model made of triangles or quads of its own, as it stands in the script data. */
typedef struct {
    short primitive;                /* MESH_* */
    short count;                    /* of triangles or quads */
    const ScriptVertex *vertices;
    const ScriptUV *texCoords;
    const char *texture;            /* file name */
    u8 format, sizeS, sizeT, textureFlags;  /* 0x10: as the texture registers take them */
    int textureAddress, paletteAddress;     /* 0x14: in video memory */
    ScriptVec pos;                  /* 0x1c */
    int flags;                      /* MESH_KEEP_* */
} ScriptMeshData;                   /* 0x2c bytes */
enum { MESH_TRIANGLES, MESH_QUADS };
enum { MESH_KEEP_TEXTURE = 1, MESH_KEEP_PALETTE = 2 };      /* do not load it again */

/* A model from the files of an archive, as it stands in the script data. */
typedef struct {
    const char *archive;
    const char *model;              /* names in the archive; the animations may be null */
    const char *nodeAnimation, *colourAnimation, *matrixAnimation;
    const char *textureAnimation, *visibilityAnimation;
    ScriptVec pos;                  /* 0x1c */
    int flags;
} ScriptModelData;                  /* 0x2c bytes */

/* ScriptModelResources.animations; ANIMATE_KEEP only for loading: leave a loaded one in place. */
enum {
    ANIMATE_NODES = 1, ANIMATE_COLOURS = 2, ANIMATE_MATRICES = 4, ANIMATE_TEXTURES = 8,
    ANIMATE_VISIBILITY = 16, ANIMATE_KEEP = 0x80
};
/* Polygon IDs can be automatic (zero for meshes), cycled or offset by the script. */
enum { MODEL_ID_AUTO, MODEL_ID_CYCLE, MODEL_ID_OFFSET };
enum { SCRIPT_MODEL_MOTIONS = 6, SCRIPT_MODEL_ANIMATION_FILES = 2 };

/* What a model from an archive has loaded; a mesh uses none of it. */
typedef struct {
    union {
        struct {
            void *file;             /* 0x94: the archive */
            void *animationFiles[SCRIPT_MODEL_ANIMATION_FILES];     /* 0x98: archives, by slot */
        };
        void *slotFiles[1 + SCRIPT_MODEL_ANIMATION_FILES];  /* 0x94: by slot + 1; slot -1: file */
    };
    void *modelFile;                /* 0xa0: the model inside the archive */
    Object3d *object;               /* 0xa4 */
    short source;                   /* 0xa8: the model of the script whose files it uses */
    u8 borrowed : 1;                /* 0xaa: Script_FreeModelResources leaves the files alone */
    u8 animations;                  /* 0xab: ANIMATE_* */
} ScriptModelResources;             /* 0x18 bytes */

/* Room for a mounted archive image, MountedArchive of game/file_system.h: that header cannot be
 * included beside a u32 of one's own. */
typedef struct MountedArchive {
    char unk00[0x68];
} MountedArchive;
struct NarcHeader;

typedef struct ScriptModel {
    ScriptObjectState state;
    union {
        ScriptMeshData mesh;        /* 0x68, when isMesh */
        ScriptModelData data;
    };
    ScriptModelResources resources;         /* 0x94 */
    ScriptVec pos, rot, scale;      /* 0xac */
    ScriptVec alpha;                /* 0xd0: x, in 16ths of 0 to 31 */
    ScriptVec shake;                /* 0xdc */
    ScriptVec brightness;           /* 0xe8: x, the palette brightness in 16ths */
    union {
        ScriptMotion motions[SCRIPT_MODEL_MOTIONS];         /* 0xf4 */
        struct {
            ScriptMotion posMotion, rotMotion, scaleMotion;
            ScriptMotion alphaMotion, shakeMotion, brightnessMotion;
        };
    };
    u32 textureSkipMask;            /* 0x154: kept when another model is loaded */
    u32 paletteSkipMask;            /* 0x158 */
    u32 drawnFrame;                 /* 0x15c */
    short paletteBrightness;        /* 0x160: the one applied last */
    short idMode;                   /* 0x162: MODEL_ID_* */
    short idOffset;                 /* 0x164 */
    short hiddenBy;                 /* 0x166: the model whose state hideWhileBusy tests, -1: own */
    u16 unk168;
    union {
        u16 flags;                  /* 0x16a */
        struct {
            u16 active : 1, visible : 1, isMesh : 1, billboard : 1;
            u16 unscaled : 1;       /* (guess) else positions and scale are drawn times 16 */
            u16 whiteDiffuse : 1, useAmbientInLists : 1;
            u16 depthUpdate : 1;    /* (guess) translucent polygons write depth */
            u16 hideWhileBusy : 1;
            u16 useNodeMask : 1;
            u16 loading : 1, : 1;
            u16 lightMask : 4;
        };
    };
} ScriptModel;                      /* 0x16c bytes */

#include "script_model_pool.h"

typedef struct {
    short first, count;
} ScriptIdRange;                    /* polygon IDs */

/* These draws use the signed counter following the pool and polygon ID ranges. */
typedef struct {
    char pad00[0x2c];
    short first, count, offsetBase, offsetCount, drawCounter;
} DrawState;

extern ModelTexture gScriptModelTexture;      /* the texture of ScriptModelState */

typedef struct {
    int count[3];
} RangeCounts;

typedef struct {
    RangeCounts initial;            /* polygon IDs in each range, to start with */
    unsigned char unexplained[28];
} ScriptRangeTable;

extern const ScriptRangeTable gScriptModelRangeCounts;

typedef struct {
    ScriptIdRange ids[3];           /* unknown, MODEL_ID_CYCLE, MODEL_ID_OFFSET */
    u16 drawCounter;                /* walks the range of MODEL_ID_CYCLE */
    u8 pad0e[2];
} ScriptModelRanges;

extern ScriptModelRanges gScriptModelRanges;

/* The model pool with the data that follows it under other labels: the texture at gScriptModelTexture, the
 * ranges and the counter at gScriptModelRanges. Some functions reach all of it from the pool. */
typedef struct {
    ScriptModelPool pool;
    ModelTexture texture;           /* 0x08: a command describes it, for an override */
    ScriptModelRanges ranges;       /* 0x28, with drawCounter at 0x34 */
} ScriptModelState;                 /* 0x38 bytes */

/* A background in the script data. */
typedef struct {
    const char *file;
    u8 colourMode, screenSize;
    u16 pad06;
    int tileOffset, paletteOffset;  /* 0x08 */
    ScriptVec pos;                  /* 0x10 */
    u32 flags;                      /* 1: extended palette, 2: tiles past the first 16 KB block,
                                     * 4: no tiles, 8: no palette */
} ScriptBackgroundData;             /* 0x20 bytes */

typedef struct ScriptBackground {
    ScriptObjectState state;
    ScriptBackgroundData data;      /* 0x68 */
    const ScriptBackgroundData *source;     /* 0x88 */
    GraphicsLoadRequest load;            /* 0x8c */
    ScriptVec pos;                  /* 0xb4 */
    ScriptMotion motion;            /* 0xc0 */
    u16 *paletteBuffer;             /* 0xd0 */
    short layer;                    /* 0xd4: 0 to 3 main BG0 to BG3, 4 to 7 sub */
    short priority;                 /* 0xd6 */
    short fadeAmount, fadeDuration, fadeStep;       /* 0xd8 */
    u16 active : 1, visible : 1;    /* 0xde */
    u16 hasData : 1;                /* (guess) set by the reset: data and source are valid */
    u16 paletteFading : 1, loading : 1;
} ScriptBackground;                 /* 0xe0 bytes */

/* A sprite of one picture, in the script data. */
typedef struct {
    const char *file;
    u8 colourMode, size;            /* size: the number of a shape and size */
    u16 pad06;
    int pictureOffset, paletteOffset;       /* 0x08: in video memory */
    ScriptVec pos;                  /* 0x10 */
    u32 flags;
} ScriptSpriteData;                 /* 0x20 bytes */

/* A sprite with cell animations, in the script data. */
typedef struct {
    char *ncgr, *nclr, *ncer, *nanr;
    u8 colourMode;                  /* 0x10 */
    u8 animationCount;              /* 0x11: how many of ScriptCellSet.cellAnimations are used */
    u8 pad12[2];
    int pictureOffset, paletteOffset;       /* 0x14 */
    ScriptVec pos;                  /* 0x1c */
    u32 flags;                      /* 1: extended palette, 2: load neither pictures nor palette */
} ScriptAnimationData;              /* 0x2c bytes */

enum { SCRIPT_SPRITE_CELLS = 24 };

/* The loaded cell animations of a sprite. */
typedef struct {
    AnimationBank *animations;
    CellBank *cells;
    CellAnimation *cellAnimations[SCRIPT_SPRITE_CELLS];     /* 0x08 */
    void *loaded[2];                /* 0x68: the files */
    u16 paused[SCRIPT_SPRITE_CELLS];
    u16 playbackFlags[SCRIPT_SPRITE_CELLS];  /* bit 0 restarts the animation */
    u32 mask;                       /* 0xd0: bit n: animation n is drawn */
} ScriptCellSet;                    /* 0xd4 bytes */

typedef struct ScriptSprite {
    ScriptObjectState state;
    union {
        struct {                    /* when isStill */
            ScriptSpriteData data;                  /* 0x68 */
            const ScriptSpriteData *source;         /* 0x88 */
            short frame;            /* 0x8c: pictures after the first one */
            GraphicsLoadRequest load;    /* 0x90 */
        } still;
        struct {
            ScriptAnimationData data;               /* 0x68 */
            const ScriptAnimationData *source;      /* 0x94 */
            ScriptCellSet set;                      /* 0x98 */
        } animated;
    };
    ScriptVec pos;                  /* 0x16c: x and y in 16ths of a pixel */
    ScriptMotion motion;            /* 0x178 */
    u16 *paletteBuffer;             /* 0x188 */
    short screen;                   /* 0x18c: 0: main */
    short priority;                 /* 0x18e */
    short order;                    /* 0x190: in the sprite list */
    short fadeAmount, fadeDuration, fadeStep;       /* 0x192 */
    u16 unk198;
    u16 active : 1, visible : 1, isStill : 1, blend : 1;            /* 0x19a */
    u16 paletteFading : 1, hideWhileLoading : 1, loading : 1;
} ScriptSprite;                     /* 0x19c bytes */

enum { SCRIPT_EFFECT_NONE, SCRIPT_EFFECT_BRIGHTNESS, SCRIPT_EFFECT_WINDOW, SCRIPT_EFFECT_BLEND };

typedef struct ScriptEffect {
    ScriptObjectState state;
    ScriptVec brightness;           /* 0x68: x: main screen, y: sub screen */
    ScriptVec windowStart, windowEnd;       /* 0x74 */
    ScriptVec blend;                /* 0x8c: coefficients and brightness */
    union {                          /* 0x98 */
        ScriptMotion motions[4];
        struct {
            ScriptMotion brightnessMotion, windowStartMotion, windowEndMotion, blendMotion;
        };
    };
    int mode;                       /* 0xd8: SCRIPT_EFFECT_* */
    short window;                   /* 0xdc: 0 and 1 main windows 0 and 1, 2 and 3 sub */
    u16 windowInside, windowOutside;        /* 0xde: plane masks */
    short engine;                   /* 0xe2 */
    u16 blendFirst, blendSecond;    /* 0xe4: plane masks */
    short blendType;                /* 0xe8: 0: alpha, 1: alpha and brightness */
    u16 active : 1, visible : 1;    /* 0xea */
} ScriptEffect;                     /* 0xec bytes */

/* LoadQueue_CancelParts takes parts out of the queued load of one object. */
typedef struct ScriptLoadCancel {
    int match;                      /* 0: by the argument of the callback */
    void *owner;                    /* that argument */
    int parts;                      /* CANCEL_* */
} ScriptLoadCancel;
enum { CANCEL_ALL, CANCEL_TEXTURE, CANCEL_PALETTE, CANCEL_CALLBACK };

extern Script *Script_GetCurrent(void);
/* A null slot selects the current script. */
extern int Script_ReplaceObjects(Script *script, u32 *commands);
extern void *Script_GetPath(int index);
extern int ScriptObject_RunCommand(ScriptObjectState *object);
extern int Script_RunMotionCommand(ScriptObjectState *object, ScriptMotion *motion,
    ScriptVec *value);
extern int Script_UpdateMotion(ScriptObjectState *object, ScriptMotion *motion, ScriptVec *value);
extern int Script_FreeMotionSlot(int slot);

extern int Script_UpdateCamera(ScriptCamera *camera);
extern int Script_SetCameraLayerPriority(ScriptCamera *camera);
extern int Script_UpdateCameraPlanes(ScriptCamera *camera);
extern int Script_SetClearColour(ScriptCamera *camera);

extern int Script_InitModelPool(int count);
extern int Script_FreeModelPool(void);
extern int Script_ResetModelDrawCounter(void);
extern ScriptModel *Script_CreateModel(const void *commands);
extern int Script_ReleaseModel(ScriptModel *model);
extern int Script_UpdateModel(ScriptModel *model);
extern int Script_ResetModel(ScriptModel *model, const ScriptMeshData *mesh);
extern int Script_LoadModel(ScriptModel *model, const ScriptModelData *data, int source,
    int parent);
extern int Script_LoadModelAnimation(ScriptModel *model, int slot, u32 flags,
    const ScriptModelData *data);
extern int Script_UnloadModelAnimation(ScriptModel *model, int slot, u32 flags);
extern int Script_IsModelBusy(ScriptModel *model);
extern Object3d *Script_GetModelObject(ScriptModel *model);
extern int Script_QueueModelLoad(ScriptModel *model);
extern int Script_FreeModelMotions(ScriptModel *model);
extern int Script_FreeModelResources(ScriptModel *model);
extern int Script_SetAnimationModes(ScriptModel *model, int mode, u32 flag, u32 value);
extern int Script_SetModelLightMask(ScriptModel *model, int index, int on);
extern int Script_SetModelTextureSkipMask(ScriptModel *model, int index, int on);
extern int Script_SetModelPaletteSkipMask(ScriptModel *model, int index, int on);
extern int Script_SetModelRanges(int *counts);

extern int Script_ReleaseBackground(ScriptBackground *background);
extern int Script_UnloadBackground(ScriptBackground *background);
/* ScriptLoadRequest.callback: arg is the object. */
extern void Script_FinishBackgroundLoad(void *arg);
extern void Script_FinishModelLoad(void *arg);
extern void Script_FinishSpriteLoad(void *arg);

extern int Script_ReleaseSprite(ScriptSprite *sprite);
extern int Script_DrawSprite(ScriptSprite *sprite);
extern int Script_UnloadSprite(ScriptSprite *sprite);
extern int Script_UnloadAnimatedSprite(ScriptSprite *sprite);
extern int Script_AddSprite(ScriptSprite *sprite);
extern int Script_AddAnimatedSprites(ScriptSprite *sprite);
extern int Script_StepSpritePalette(ScriptSprite *sprite);

extern int Script_UpdateEffect(ScriptEffect *effect);
extern int Script_EnableWindowEffect(ScriptEffect *effect);
extern int Script_DisableWindowEffect(ScriptEffect *effect);
extern int Script_SetWindowMasks(ScriptEffect *effect);

extern int LoadQueue_AddOrReplace(ScriptLoadRequest *request);
extern int LoadQueue_CancelParts(ScriptLoadCancel *cancel);
/* LoadQueue_Run: read the next file, or only copy one that is in memory. */
enum { LOADS_READ = 1, LOADS_COPY = 2 };
extern int LoadQueue_Run(int mode);

#endif /* GAME_SCRIPT_OBJECTS_H_ */
