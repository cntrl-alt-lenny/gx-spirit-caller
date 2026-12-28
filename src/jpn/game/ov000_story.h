/* game/ov000_story.h: what overlay 0 and the map, overlay 11, use; ov000_core.h has what the other
 * scenes use too. */
#ifndef GAME_OV000_STORY_H_
#define GAME_OV000_STORY_H_

#include "../game/file_names.h"

#include "../game/angle_tables.h"

#include "../game/card_data.h"
#include "ov000_core.h"

typedef long long s64;
#define FX_MUL(a, b) ((int)(((s64)(a) * (b) + 0x800) >> 12))
extern int Fx_Divide(int numerator, int denominator);         /* a / b with 12 fraction bits */
extern int FX_Sqrt(int value);
extern short FX_Atan2(int y, int x);            /* radians, 12 fraction bits */
#define RADIANS_TO_ANGLE(r) ((short)(((s64)(r) * 0x28be60db9391LL + 0x80000000000LL) >> 44))
extern int VEC_Distance(Vec3 *a, Vec3 *b);
extern int VEC_Mag(Vec3 *vector);

/* Sine and cosine of 4,096 angles, 12 fraction bits. An angle of 0x10000 is a turn. */
#define SINE(angle) gSinCosTable[((angle) >> 4) * 2]
#define COSINE(angle) gSinCosTable[((angle) >> 4) * 2 + 1]

/* The camera */
extern void Ov000_ApplyCameraAngles(Camera *camera);
extern void Ov000_FindCameraAngles(void);
extern void Ov000_StartCameraMove(int x, int y, int z);
extern void Ov000_StepCameraMove(void);

/* The path, ov000_core.h */
extern void Ov000_ReservePathPoints(CurvePath *path, int capacity);
extern void Ov000_AppendPathPoint(CurvePath *path, const Vec3 *point, int duration);
extern void Ov000_FindPathTangents(CurvePath *path);
extern void Ov000_SmoothPathTangents(CurvePath *path);
extern void Ov000_ScalePathTangents(CurvePath *path);
extern void Ov000_FindStartTangent(Vec3 *tangent, CurvePath *path, int point);
extern Vec3 Ov000_FindEndTangent(CurvePath *path, int point);
extern void Ov000_FindPathPoint(Vec3 *point, const CurvePath *path, int time);
extern void Ov000_FindCurvePoint(Vec3 *point, const Vec3 *start, const Vec3 *startTangent,
    const Vec3 *end, const Vec3 *endTangent, int time);
extern int Ov000_MeasurePath(const CurvePath *path, short start, short end, short step);
extern void VEC_Add(const Vec3 *a, const Vec3 *b, Vec3 *result);
extern void VEC_Subtract(const Vec3 *left, const Vec3 *right, Vec3 *result);
extern void VEC_Normalize(const Vec3 *vector, Vec3 *out);
static inline void SetTangent(PathPoint *point, const Vec3 *tangent) {
    point->tangent.x = tangent->x;
    point->tangent.y = tangent->y;
    point->tangent.z = tangent->z;
}

/* Memory blocks in a list; nothing that is known puts one into it. */
typedef struct ListedBlock {
    char pad00[0xc];
    struct ListedBlock *next;
} ListedBlock;
extern ListedBlock *gOv000_BlockList;

/* Something with a path; only overlay 12 has one, and never uses it. */
typedef struct PathOwner {
    int unk00;
    char pad04[0x40];
    u32 : 31, unk44_31 : 1;
    char pad48[8];
    CurvePath *path;               /* 0x50 */
} PathOwner;
extern void Ov000_ClearPathOwnerState(PathOwner *owner);
extern void Ov000_ResetPathOwner(PathOwner *owner);

/* Hue 0 to FX(360), saturation and value 0 to FX(1), red, green and blue 0 to FX(255). */
extern void Ov000_RgbToHsv(int r, int g, int b, int *h, volatile int *s, int *v);
extern void Ov000_HsvToRgb(int *r, int *g, int *b, int h, int s, int v);

/* Registers of the windows and of the effects of the planes */
#define BLDCNT_EFFECT 0xc0          /* 0x80 and 0xc0 change the brightness */
#define BLDCNT_BLEND 0x40
#define REG_WIN1H (*(volatile u16 *)0x04000042)
#define REG_WIN1V (*(volatile u16 *)0x04000046)
#define REG_BLDALPHA (*(volatile u16 *)0x04000052)
#define REG_DB_WIN1H (*(volatile u16 *)0x04001042)
#define REG_DB_WIN1V (*(volatile u16 *)0x04001046)
#define REG_DB_BLDALPHA (*(volatile u16 *)0x04001052)

/* The two screens. Nothing here sets up the windows: Ov000_InitScreens clears them. */
typedef struct {
    short left, top, right, bottom; /* pixels */
} ScreenRect;
typedef struct {
    u32 inside : 5;                 /* the planes that are seen in the window */
    u32 changed : 1, : 26;
} WindowPlanes;
typedef struct {
    ScreenRect rect;
    WindowPlanes planes;
} ScreenWindow;                     /* 0xc bytes */
typedef struct {
    u32 blendFirst : 7, blendSecond : 7;    /* planes */
    u32 blendChanged : 1;
    u32 weightsChanged : 1;         /* set and cleared, never read */
    u32 firstWeight : 5, secondWeight : 5, : 6;
    u32 lastWeights : 10, : 22;     /* 0x04: as they were last written to the register */
    u32 brightPlanes : 8;
    u32 brightChanged : 1;
    u32 wholeScreen : 1;            /* bright: all planes */
    s32 brightness : 6, lastBrightness : 6;
    u32 : 10;
    u32 planes : 8, lastPlanes : 8, : 16;   /* 0x0c: that are shown */
    ScreenWindow windows[2];
    u32 windowMode : 3;             /* 0x28: which windows are on */
    u32 lastWindowMode : 3;
    u32 outside : 5, : 21;          /* the planes that are seen outside the windows */
} ScreenState;                      /* 0x2c bytes */
/* The fade of both screens */
typedef struct {
    u32 left : 8;                   /* 255 to 0 */
    u32 out : 2;
    u32 white : 2;
    u32 step : 8, : 12;             /* for each frame */
} Fade;
typedef struct {
    ScreenState states[2];
    Fade fade;
} Screens;                          /* 0x5c bytes */
extern Screens gOv000_Screens;
/* Two parts of it that have a label of their own: the fade, and the states from `windows` on. */
extern Fade gOv000_Fade;
extern struct {
    ScreenWindow windows[2];
    int unk18[5];
} gOv000_ScreenWindows[2];
extern void Ov000_WriteScreenWindow(int screen, int window, int inside, int outside);
extern void Ov000_WriteWindowMode(int screen, int mode);
extern void Ov000_StopBrightnessEffect(int screen);
extern void Ov000_UpdateFade(void);

/* The scroll bar */
extern u32 Ov000_PlaceThumb(Ov000Curve *bar);
extern u32 Ov000_FindScrollValue(Ov000Curve *bar);
extern void Ov000_ScrollDown(Ov000Curve *bar);
extern void Ov000_ScrollUp(Ov000Curve *bar);
extern void Ov000_ScrollPageDown(Ov000Curve *bar);
extern void Ov000_ScrollPageUp(Ov000Curve *bar);
extern int Ov000_FindScrollBarPart(Ov000Curve *bar, u32 x, u32 y);

/* The files that the overlay loads */
extern char gOv000_MapObjNcer[], gOv000_MapObjNanr[], gOv000_MapObjNcgr[], gOv000_MapObjNclr[];
extern char gOv000_MenuCursorNcer[], gOv000_MenuCursorNanr[];
extern char gOv000_MenuCursorNcgr[], gOv000_MenuCursorNclr[];
extern char gOv000_MapButtonNcer[], gOv000_MapButtonNanr[];
extern char gOv000_MapButtonNcgr[], gOv000_MapButtonNclr[];
extern char gOv000_MenuPicture2[], gOv000_MenuPicture3[], gOv000_MenuPicture4[];
/* "Bottom" and "square" are guesses from the names of the files, chrfade_bt and chrfade_sq. */
extern char gOv000_FadeMaskPicture[], gOv000_WipeBottomPicture[];
extern char gOv000_WipeSquarePicture[], gOv000_WipeSquareLtPicture[];

/* The graphics of the menus. They come in two kinds: the menu on layer 3, and on layer 0. */
#define MENU_SIZES 3                /* 2 to 4 choices */
typedef struct {
    const char *paths[MENU_SIZES];
} MenuPictures;
extern const MenuPictures gOv000_MenuPictures, gOv000_MenuPicturesOnBg0;
extern const Vec3 gOv000_LabelPosition, gOv000_LabelPositionOnBg0;
extern const SpriteFiles gOv000_ButtonFiles, gOv000_ButtonFilesOnBg0;
extern const SpriteFiles gOv000_TextIconFiles, gOv000_CursorFiles;

/* The back button of a menu: tables with one button each. The numbers behind them are not used. */
#define BACK_BUTTONS 1
typedef struct {
    u8 animation, frame;
} ButtonAnimation;
typedef struct {
    u16 x, y;                       /* or width and height */
} ButtonPoint;
typedef int (*ButtonDraw)(Ov000Button *button);
extern const ButtonAnimation gOv000_BackButtonAnimations[BACK_BUTTONS];
extern const struct BackButtonAnimationsOnBg0 {
    ButtonAnimation buttons[BACK_BUTTONS];
    short unused[2];
} gOv000_BackButtonAnimationsOnBg0;
extern const struct BackButtonDraws {
    ButtonDraw buttons[BACK_BUTTONS];
    int unused[6];
} gOv000_BackButtonDraws;
extern const ButtonDraw gOv000_BackButtonDrawsOnBg0[BACK_BUTTONS];
extern const struct BackButtonPlaces {
    ButtonPoint buttons[BACK_BUTTONS];
    int unused[3];
} gOv000_BackButtonPlaces;
extern const struct BackButtonPlacesOnBg0 {
    ButtonPoint buttons[BACK_BUTTONS];
    int unused[1];
} gOv000_BackButtonPlacesOnBg0;
extern const struct BackButtonSizes {
    ButtonPoint buttons[BACK_BUTTONS];
    int unused[2];
} gOv000_BackButtonSizes;
extern const ButtonPoint gOv000_BackButtonSizesOnBg0[BACK_BUTTONS];
extern int Ov000_DrawBackButton(Ov000Button *button);

/* Where a layer (LAYER_...) has its map and its tiles; for a sprite layer, its pictures. */
extern void *Layer_GetMap(int layer);
extern void *Layer_GetTiles(int layer);

/* A text on sprites, in one row or more */
typedef struct {
    Vec3 position;                  /* z is not used */
    char *text;                     /* 0x0c */
    u32 tiles;                      /* where in the sprite memory */
    TextDraw draw;
    int engine;                     /* 0x18: ENGINE_... */
    u32 shown : 1;
    u32 changed : 1;                /* to be drawn again */
    u32 size : 4;                   /* of the letters */
    u32 width : 6, height : 6;      /* tiles; the width counts in steps of 4 */
    u32 unk1c_18 : 6;
    u32 order : 6;                  /* in the list of sprites */
    u32 : 2;
    u32 palette : 4, colour : 4, shadow : 4;
    u32 blend : 2, : 18;            /* 1: half transparent */
} Label;                            /* 0x24 bytes */
extern void Ov000_InitLabel(Label *label, int width, int height, int tiles, int engine,
    int unk1c_18, int order, int palette, int colour, int shadow);
extern void Ov000_SetLabelPosition(Label *label, Vec3 position);
extern void Ov000_SetLabelText(Label *label, char *text, int size);
extern char *Ov000_GetLabelTiles(const Label *label);
extern void Ov000_GetLabelSize(const Label *label, int *width, int *height);
extern void Ov000_DrawLabel(Label *label);
extern void Ov000_ShowLabel(Label *label, u32 shown);
extern void Ov000_UpdateLabel(Label *label);

/* A person on the upper screen, from the waist up. There are two, at the left and at the right. */
#define PORTRAITS 2
#define EXPRESSIONS 8
enum { PART_PERSON, PART_EYES, PART_MOUTH, PARTS };         /* three sprites for each */
typedef struct {
    int format, extended;
    u32 size;
    void *colours;
} PaletteData;
typedef struct Portrait {
    AnimationBank *animations;
    CellBank *cells;
    CellAnimation *sprites[EXPRESSIONS * PARTS];            /* 0x08 */
    void *loaded[2];                /* 0x68 */
    void *coloursFile;
    PaletteData *colours;
    int pictureOffset, paletteOffset;                       /* 0x78 */
    int x, y;                       /* 0x80: from the middle of the screen, 12 fraction bits */
    int startX, startY, deltaX, deltaY;                     /* of a move */
    union {
        struct {
            u32 person : 8;         /* the number in the file names */
            u32 expression : 4;
            u32 layer : 5;          /* LAYER_... of the sprites */
            u32 priority : 2, order : 5;
            u32 extendedPalette : 1;
            u32 talking : 1;        /* the mouth moves */
            u32 blinking : 1;       /* and the eyes do */
            u32 shown : 1;
            u32 animated : 1;       /* its animations run */
            u32 separateColours : 1;        /* they go to video memory in the vertical blank */
            u32 coloursWaiting : 1, : 1;
        };
        u32 flags;                  /* 0x98 */
    };
    u32 moveTime : 8, moveLength : 8;       /* frames */
    u32 paletteSize : 16;
} Portrait;                         /* 0xa0 bytes */
extern Portrait gOv000_Portraits[PORTRAITS];
extern int Duelist_IsSpirit(int id);           /* is it a spirit? It has no icon */
extern int CellAnimation_IsPlaying(CellAnimation *sprite);            /* does it still play? */
/* The same as SpriteList_AddCell with the cell that the animation shows. */
extern Sprite *SpriteList_AddAnimation(int engine, CellAnimation *anim, int *position,
        u16 affineIndex,
    int doubleSize, void *matrix, int order, int priority, int pictureOffset, int palette,
    int mode, int mosaic);
extern int Layer_GetSpriteEngine(int layer);            /* the engine of a sprite layer */
extern void SpriteFile_SendPalette(PaletteData *palette, int offset, int engine, void *location,
        int size);
/* The formats of the paths; those by language have one more place, for the letter. */
#define LAST_PERSON 0x5f
#define PERSON_BY_LANGUAGE 0x37
typedef struct {
    const char *normal[4];
    const char *byLanguage[4];
} PortraitFormats;
extern const PortraitFormats gOv000_PortraitFormats;
extern void Ov000_InitPortrait(Portrait *portrait);
extern int Ov000_IsPortraitMoving(Portrait *portrait);
extern void Ov000_LoadPortrait(Portrait *portrait, int person, int paletteSize);
extern void Ov000_LoadPortraitFiles(Portrait *portrait, char **paths, int paletteSize);
extern void Ov000_WritePortraitPaths(int person, char **paths);
extern void Ov000_SendPortraitColours(Portrait *portrait);
extern int Ov000_FreePortrait(Portrait *portrait);
extern void Ov000_SetExpression(Portrait *portrait, u32 expression);
extern void Ov000_UpdatePortrait(Portrait *portrait);
extern void Ov000_DrawPortrait(Portrait *portrait);
extern void Ov000_SetPortraitPosition(Portrait *portrait, int x, int y);
extern void Ov000_MovePortrait(Portrait *portrait, int x, int y, int frames);
extern void Ov000_SetPortraitTalking(Portrait *portrait, u32 talking);

/* The scripts, /BSC/*.bysc: programs for a small stack machine, as from a compiler like that of
 * PL/0. They call the commands below by number; the game has the names of those as well. */
typedef struct {
    int op;                         /* OP_... */
    int a, b;
} Instruction;
enum {
    OP_PUSH,                        /* the number a */
    OP_OPERATE,                     /* OPERATE_... a */
    OP_LOAD,                        /* the variable b of level a */
    OP_STORE,
    OP_CALL,                        /* the function at b; its variables are level a + 1 */
    OP_COMMAND,                     /* the command b; then the script rests until the next frame */
    OP_FUNCTION,                    /* the command b, which has a result */
    OP_RETURN,                      /* from a function with b arguments, whose level is a */
    OP_RESERVE,                     /* a variables */
    OP_JUMP,                        /* to a */
    OP_JUMP_IF_0
};
enum {
    OPERATE_NEGATE, OPERATE_ADD, OPERATE_SUBTRACT, OPERATE_MULTIPLY, OPERATE_DIVIDE, OPERATE_ODD,
    OPERATE_EQUAL, OPERATE_LESS, OPERATE_GREATER, OPERATE_UNEQUAL, OPERATE_NOT_GREATER,
    OPERATE_NOT_LESS, OPERATE_NOTHING_12, OPERATE_NOTHING_13,
    OPERATE_REST, OPERATE_DROP_AND_REST,        /* until the next frame */
    OPERATE_DROP
};
enum { SCRIPT_FADE_BRIGHTNESS, SCRIPT_FADE_BLEND };
enum { SCREEN_MAIN = 1, SCREEN_SUB = 2 };       /* bits for the two engines */

typedef struct {
    int bases[5];                   /* 0x1f40: where the variables of each level start; also
                                     * gOv000_LevelBases */
    Instruction *code;              /* 0x1f54 */
    int sp, pc;                     /* the first free place of the stack; the next instruction */
    char *text;                     /* 0x1f60: the last one of DrawText */
    int unk1f64[2];
    int unk1f6c;                    /* a script starts with 0; nothing uses it that is known */
    int loopSound;                  /* 0x1f70: it goes on until it is stopped */
    u32 ambienceTime : 10;          /* 0x1f74: frames to the next one */
    u32 ambience : 8;               /* BIRDS_... */
    u32 fromFile : 1;               /* loaded by Ov000_RunScriptFile */
    u32 isDone : 1, isPaused : 1;
    u32 speaker : 2;                /* a bit for each portrait that talks */
    s32 brightFrom : 8;
    u32 : 1;
    s32 brightTo : 8;               /* 0x1f78 */
    s32 blendFrom : 8, blendTo : 8;
    u32 fadeStep : 8;
    u32 fadeLeft : 8;               /* 0x1f7c: 255 to 0 */
    u32 fadeKind : 1, fadeScreens : 2;      /* SCRIPT_FADE_..., SCREEN_... */
    u32 isSaved : 1;                /* the last SaveGame had no error */
    u32 unk1f7c_12 : 8;             /* as unk1f6c */
    u32 firstVariant : 8, : 4;      /* the picture that was there when the script began */
    u32 firstPicture : 8, firstPartOfDay : 8, firstEffect : 8;      /* 0x1f80 */
    u32 waitTime : 8;
    u32 place : 4;                  /* 0x1f84: STORY_PLACE_... */
    u32 menuBack : 2, : 26;         /* BACK_...: how its menus can be left */
    int firstMusic;
} ScriptState;                      /* 0x4c bytes */
#define STACK_SIZE 2000
typedef struct {
    int stack[STACK_SIZE];
    ScriptState state;              /* 0x1f40 */
} Script;
extern Script gOv000_Script;
extern int gOv000_LevelBases[];

/* Probably the original has one structure for all that follows, of which gOv000_ScriptWork is the
 * start; the labels are places inside it. */
extern struct {
    int unk00;
    PackFiles packNames;            /* 0x04: also gOv000_PackNamesWork */
    CardFiles cardData;               /* 0x10: also gOv000_CardDataWork */
    int stack[STACK_SIZE];          /* 0x4c: gOv000_Script starts here */
} gOv000_ScriptWork;
extern PackFiles gOv000_PackNamesWork;
extern CardFiles gOv000_CardDataWork;
extern struct {
    char pad000[0xf8c];
    ScriptState state;
} data_ov000_021c8b60;              /* 0x1000 behind gOv000_ScriptWork */
extern struct {
    char pad000[0xf40];
    ScriptState state;
} data_ov000_021c8bac;              /* 0x1000 behind gOv000_Script */

/* A command returns 0 when it has to run again in the next frame, or its result. */
#define COMMANDS 54
typedef struct {
    char name[256];
    int argumentCount;
} CommandName;
extern CommandName gOv000_CommandNames[COMMANDS];
extern int Ov000_CmdDrawText(int *args);
extern int Ov000_CmdWaitText(int *args);
extern int Ov000_CmdBustupSet(int *args);
extern int Ov000_CmdBustupExp(int *args);
extern int Ov000_CmdBustupMove(int *args);
extern int Ov000_CmdWaitMove(int *args);
extern int Ov000_CmdName(int *args);
extern int Ov000_CmdNameIdx(int *args);
extern int Ov000_CmdSelect(int *args);
extern int Ov000_CmdWaitSelect(int *args);
extern int Ov000_CmdGetSelResult(int *args);
extern int Ov000_CmdAddTime(int *args);
extern int Ov000_CmdSetTimeMin(int *args);
extern int Ov000_CmdGotoNextDay(int *args);
extern int Ov000_CmdGetTime(int *args);
extern int Ov000_CmdSaveGame(int *args);
extern int Ov000_CmdSetFold(int *args);
extern int Ov000_CmdGetWriteError(int *args);
extern int Ov000_CmdGameHalt(int *args);
extern int Ov000_CmdSetDuelType(int *args);
extern int Ov000_CmdSetBg(int *args);
extern int Ov000_CmdSetBgImm(int *args);
extern int Ov000_CmdSetBgNow(int *args);
extern int Ov000_CmdSetBgRoomBtm(int *args);
extern int Ov000_CmdWaitBg(int *args);
extern int Ov000_CmdGetBgNum(int *args);
extern int Ov000_CmdRetBg(int *args);
extern int Ov000_CmdWipe(int *args);
extern int Ov000_CmdWaitWipe(int *args);
extern int Ov000_CmdWindow(int *args);
extern int Ov000_CmdWinWait(int *args);
extern int Ov000_CmdPlayBGM(int *args);
extern int Ov000_CmdStopBGM(int *args);
extern int Ov000_CmdPlaySE(int *args);
extern int Ov000_CmdStopSE(int *args);
extern int Ov000_CmdPlayLastBGM(int *args);
extern int Ov000_CmdPlayFirstBGM(int *args);
extern int Ov000_CmdSetFlag(int *args);
extern int Ov000_CmdGetFlag(int *args);
extern int Ov000_CmdSetBright(int *args);
extern int Ov000_CmdSetBlend(int *args);
extern int Ov000_CmdSetBrightWait(int *args);
extern int Ov000_CmdMoveToStructure(int *args);
extern int Ov000_CmdWaitMoveToStructure(int *args);
extern int Ov000_CmdSetNextMode(int *args);
extern int Ov000_CmdWaitTime(int *args);
extern int Ov000_CmdWinWave(int *args);
extern int Ov000_CmdStopMapBGM(int *args);
extern int Ov000_CmdSetBlackRoom(int *args);
extern int Ov000_CmdInitTarget(int *args);
extern int Ov000_CmdMapWarp(int *args);
extern int Ov000_CmdGetFirstSpirit(int *args);
extern int Ov000_CmdStopMapWin(int *args);
extern int (*gOv000_Commands[COMMANDS])(int *args);

extern void *Ov000_GetScript(void);
extern void Ov000_FreeScript(void);
extern void Ov000_PauseScript(u32 paused);
extern u32 Ov000_IsScriptPaused(void);
extern void Ov000_StepScript(void);
extern int Ov000_UpdateScriptFades(void);
extern char *Ov000_GetDuelistName(int duelist, int unused);
extern int Ov000_GetTextLength2(const char *text);
extern void Ov000_SetScriptMenuBack(u32 back);
extern void Ov000_PlayPlaceMusic(void);
extern void Ov000_SetAcademyBackground(int variant, int picture, int partOfDay);
extern void Ov012_ShowObjectPicture(int atOnce);        /* in the player's room */
extern void Ov012_LoadBackground(int view);

/* Sounds of a place: some at random intervals, or one that goes on and on. */
/* The birds are guesses from the places on the map: the harbour by day, the forest at night. */
enum { BIRDS_NONE, BIRDS_SEAGULLS, BIRDS_OWLS };        /* sounds 0xc1 and 0xc4 and the next */
extern void Ov000_SetAmbience(u32 ambience);
extern void Ov000_UpdateAmbience(void);
extern void Ov000_PlayLoopSound(int sound);
extern void Ov000_StopLoopSound(void);

/* The files with scripts and their texts */
extern struct {
    u32 *offsets;
    char *texts;
} gOv000_ScriptTexts;
extern void Ov000_FreeScriptTexts(void);
extern void Ov000_LoadScriptTexts(int language);
extern char *Ov000_GetScriptText(int text);     /* from 1 */
extern int Ov000_FindChapterScript(char *path, int number);
extern int Ov000_FindDuelistScript(char *path, int chapter, int part, int duelist, int kind);
extern int Ov000_FindScript(char *path, int chapter, int part, int duelist, int kind);
/* The kinds of scripts of a duelist; the first five depend on the chapter. */
enum {
    SCRIPT_NOBTL, SCRIPT_BEBTL, SCRIPT_WIN, SCRIPT_LOSE, SCRIPT_DRAW, SCRIPT_FASTINP,
    SCRIPT_GETCLOTH, SCRIPT_GETSPDUEL, SCRIPT_TOROKU, SCRIPT_PLZRECIP, SCRIPT_PLZCARD,
    SCRIPT_PLZCARD2, SCRIPT_GETBCLOTH, SCRIPT_GETNCLOTH, SCRIPT_REGIST
};
typedef struct {
    const char *suffix[SCRIPT_REGIST + 1];
    const char *files[140][64];
} StoryScriptNames;

extern StoryScriptNames gOv000_ScriptNames;
extern const u16 gOv000_DuelistChapters[][16];  /* 100 * chapter + part of its scripts */

extern char gSave_Name[];                    /* gSave.name */
extern char *Card_GetName(int id);           /* its name */
extern void PackText_LoadNames(int language);        /* loads the names of the packs */
extern void PackText_Free(void);                /* frees them */
extern char *PackText_GetName(int index);           /* and gives one */
extern char *Duelist_GetShortName(int duelist);
extern void PackText_SetWork(PackFiles *files);      /* of the names of the packs */

/* What the commands use of main and of the map, overlay 11 */
extern int gSave_ScriptFlags[];                     /* numbers for the scripts, in the saved game */
extern int SysWork_GetTimeSlot(void);                 /* the time of the day in 16 steps */
extern void SysWork_SetTimeSlot(int slot);            /* sets it */
extern void SysWork_AddTime(int ticks);          /* lets time pass, to the end of the day at most */
extern void SysWork_StartDayAtTimeZero(void);
extern int Scene_GetDefaultBgVariant(int place, int area);  /* the variant of a picture: always 1 */
extern void OS_Halt(void);
extern int Ov011_GetPlayerPicture(int *area, int *spot);    /* the picture for the player's place */
extern void Ov011_ShowPicture(int atOnce);
extern void Ov011_PlacePeople(void);
extern void Ov011_EnterAreaAt(int area, int x, int y);
extern void Ov011_GoToGoal(int goal);
extern int Ov011_GetGoalStep(void);
/* The place of a duel, by the third argument of SetDuelType and the part of the day */
extern u8 gOv000_DuelPlaces[][3];

/* The picture behind the portraits, on BG0; some effects have a second one behind it on BG1. */
enum { CHANGE_NONE, CHANGE_DARK, CHANGE_WHITE };            /* nothing known sets the last one */
enum {
    EFFECT_NONE,
    EFFECT_SCROLLING,               /* the picture behind moves to the side */
    EFFECT_SCROLLING_SWINGING,      /* and its colours should swing, but do not:
                                     * see Ov000_ShiftColours */
    EFFECT_TURNING,                 /* its colours go through all hues */
    EFFECT_4,                       /* it only stands there */
    EFFECT_SWINGING,                /* the colours of the picture itself swing */
    EFFECT_RISING                   /* and it moves up */
};
/* Pictures with an effect, and the variant that is a black picture */
#define PICTURE_SWINGING 0x33
#define PICTURE_RISING 0x40
#define BLACK_VARIANT 0xff
enum { WIPE_FROM_LEFT, WIPE_FROM_EDGES, WIPE_FROM_MIDDLE, WIPE_DIAGONAL, WIPE_DIAGONAL_HALVES };
typedef struct {
    void *paletteFile;              /* a guess: Ov000_LoadBackgroundPalette */
    void *backFile;
    u16 *backColours;               /* 0x08: as they are in the file */
    int unk0c[3];
    int phase;                      /* 0x18: of the colours, FX(...) */
    u32 scroll;
    u32 change : 4;                 /* 0x20: CHANGE_... */
    u32 time : 8;
    u32 variant : 8, picture : 8, : 4;      /* the chosen one */
    u32 partOfDay : 5;              /* 0x24 */
    u32 nextVariant : 8, nextPicture : 8, nextPartOfDay : 5;        /* it comes after this one */
    u32 effect : 4, : 2;            /* EFFECT_... */
    u32 loadedVariant : 8, loadedPicture : 8, loadedPartOfDay : 5, loadedEffect : 4, : 7;
    union {
        struct {
            u32 wipeTime : 8;       /* 0x2c: 255 to 0 */
            u32 wipePattern : 4;    /* WIPE_... */
            u32 wipeUncovers : 1, : 8;
            u32 backColoursWaiting : 1;     /* for the vertical blank */
            u32 frontColoursWaiting : 1;
            u32 frontLoaded : 1, : 8;
        };
        u32 flags;
    };
} Background;                       /* 0x30 bytes */
#define FRONT_COLOURS_WAITING 0x400000
#define FRONT_LOADED 0x800000
extern u16 gOv000_BackgroundColours[256];           /* of BG0, as in the file */
extern u16 gOv000_ShiftedColours[256];              /* and as they are shown */

/* The colours of a loaded picture: the part "PALT" of the file, behind 12 bytes. */
#define FILE_PART_PALETTE 0x50414c54
#define FILE_COLOURS(file) ((u16 *)(GraphicsFile_FindBlock(file, FILE_PART_PALETTE) + 12))
struct GraphicsFile;
extern void *GraphicsFile_FindBlock(struct GraphicsFile *file, u32 tag);
extern int File_Exists(const char *path);         /* is there such a file? */
extern u32 SysWork_GetBackgroundVariant(void);
extern void Vram_BeginSubBgPaletteLoad(void);                    /* before and after the extended palettes of */
extern void Vram_EndSubBgPaletteLoad(void);                    /* the sub engine's layers are loaded */

/* Colours with 5 bits for red, green and blue, and with components from 0 to FX(255) */
static inline void SplitColour(u16 colour, int *r, int *g, int *b) {
    *r = colour & 31;
    *g = (colour >> 5) & 31;
    *b = (colour >> 10) & 31;
}
static inline int ExpandColour(int value) {
    return (value << 12) * 255 / 31;
}
#define COMPONENT(n) (((n) * 31 / 255 >> 12) & 31)
#define JOIN_COLOUR(r, g, b) \
    (COMPONENT(r) | ((u16)(COMPONENT(b) << 10) | (COMPONENT(g) << 5)))

enum { SHIFT_HUE, SHIFT_SATURATION, SHIFT_VALUE };
extern void Ov000_ShiftColours(int front, int component, int from, int to, int phase);
extern void Ov000_SwingColours(int front, int component, int from, int to);
extern void Ov000_TurnHue(void);
extern int Ov000_IsBackgroundChanging(void);
extern int Ov000_IsWipeDone(void);
extern void Ov000_StartWipe(int pattern, int uncovers);
extern void Ov000_StartRisingEffect(void);
extern void Ov000_StartSwingingEffect(void);
extern void Ov000_SetBackgroundBlend(void);
extern void Ov000_UpdateBackground(void);
extern void Ov000_GetBackground(int *variant, int *picture, int *partOfDay, int *effect);
extern void Ov000_LoadBackground(int variant, int picture, int partOfDay);
extern void Ov000_LoadChosenBackground(void);
extern void Ov000_LoadBackgroundNow(int variant, int picture, int partOfDay);
extern void Ov000_LoadBackgroundPalette(void);
extern void Ov000_FreeWindow(void);

/* The paths; %x is the part of the day, a to c. */
typedef struct {
    const char *formats[13];
} BackgroundFormats;
typedef struct {
    const char *formats[6];         /* by effect */
} SpecialBackgroundFormats;
extern const BackgroundFormats gOv000_BackgroundFormats;
extern const SpecialBackgroundFormats gOv000_SpecialBackgroundFormats;
extern const char gOv000_BlackBackground[];
extern void Ov000_AdjustBackground(int *variant, int *picture, int *partOfDay);
extern void Ov000_WriteBackgroundFilePath(int variant, int picture, int partOfDay, int effect,
    char *path, int kind);
extern void Ov000_WriteBackgroundPath(int variant, int picture, int partOfDay, int effect,
    char *path);
extern void Ov000_WriteBackgroundPalettePath(int variant, int picture, int partOfDay, int effect,
    char *path);

/* The window for texts, on the sub engine, and the menu, on the main one. The scenes show the main
 * engine on the lower screen, so that the pen works for the menu. */
enum { WINDOW_NAMED, WINDOW_CENTRED };      /* style: with a name above the text, or one line */
enum { WINDOW_CLOSED, WINDOW_OPENS, WINDOW_BAR_OPENS, WINDOW_OPEN, WINDOW_BAR_CLOSES,
    WINDOW_BAR_CLOSING, WINDOW_CLOSES };    /* phase */
enum { BACK_NONE, BACK_BUTTON };            /* back; other values: only the key B */
enum { ICON_TOUCH = 1, ICON_FINGER = 2, ICONS = 8 };       /* "touch the screen"; it points down */
#define WINDOW_BUTTONS 8
typedef struct Point {
    int x, y;                       /* 12 fraction bits */
} Point;
typedef struct {
    AnimationBank *iconAnimations;
    CellBank *iconCells;
    CellAnimation *icons[ICONS];    /* 0x08 */
    void *iconsLoaded[2];           /* 0x28 */
    AnimationBank *cursorAnimations;
    CellBank *cursorCells;
    int unk38[2];
    CellAnimation *cursors[2];      /* 0x40 */
    CellAnimation *buttons[WINDOW_BUTTONS];
    void *cursorsLoaded[2];         /* 0x68 */
    int unk70[2];
    Label label;                    /* 0x78: the chosen line, half transparent */
    char choicesCopy[0xa8];         /* 0x9c */
    Point cursorStart, cursor;      /* 0x144 */
    Ov000Button backButton[BACK_BUTTONS];                   /* 0x154 */
    int unk168;
    void (*loadMenu)(int size);     /* 0x16c */
    int (*load)(void);
    void (*free)(void);             /* 0x174: nothing sets it */
    TextState nameState, textState, headingState, choiceState;
    int unk248;
    char *name, *text;              /* 0x24c */
    char *heading, *choices;        /* freed when they are drawn */
    void *barFile, *frameFile;
    int textTiles;                  /* 0x264: where they are in the layer, or 0 */
    int menuTiles;
    union {
        struct {
            u32 cursorSounds : 4;   /* makes no difference: all kinds sound the same */
            u32 spritesLoaded : 1;
            u32 barColoursWaiting : 1, frameColoursWaiting : 1;     /* for the vertical blank */
            u32 style : 2;          /* WINDOW_... */
            u32 back : 2;           /* BACK_... */
            u32 labelStale : 1;
            u32 confirmed : 1;
            u32 cursorTime : 8;     /* 255 to 0 */
            u32 size : 2;           /* two choices less than there are */
            u32 phase : 8, : 1;
        };
        u32 flags;                  /* 0x26c */
    };
    union {
        struct {
            u32 timer : 8;
            u32 textRuns : 1;
            u32 hurry : 1;          /* a letter in every frame */
            u32 fingerShown : 1;    /* instead of the other icon; no sound for the key */
            u32 waitsForKey : 1;
            u32 choice : 4;         /* from 1 */
            u32 menuTime : 8;       /* 0 to 255 */
            u32 menuPhase : 8;      /* MENU_PHASE_... */
        };
        u32 textFlags;              /* 0x270 */
    };
    u32 loaded : 1;                 /* 0x274 */
    u32 open : 1;
    u32 nameColour : 4;
    u32 noBar : 1;
    u32 barHeight : 3;              /* rows of tiles */
    u32 lastBarHeight : 3;
    u32 unk274_13 : 1;              /* nothing that is known reads it */
    u32 menuPlanes : 8;             /* PLANE_... of the menu's layer */
    u32 wave : 8, : 2;              /* 255 to 0: the window shakes */
    u32 waveStep : 8, waveWidth : 8;
    u32 startsClosed : 1, : 15;
} StoryWindow;                      /* 0x27c bytes */

typedef struct {
    u8 floatTime;                   /* portraits that float go up and down */
    char pad01[3];
    s32 unk04_0 : 4, unk04_4 : 4, : 24;
    Background background;
    StoryWindow window;             /* 0x38 */
} Story;                            /* 0x2b4 bytes */
extern Story gOv000_Story;
/* Parts of it that have a label of their own */
extern Background gOv000_Story_Background;
extern StoryWindow gOv000_Story_Window;
extern CellBank *gOv000_Story_IconCells;               /* window.iconCells */
extern CellAnimation *gOv000_Story_Icons[ICONS];           /* window.icons */
extern CellAnimation *gOv000_Story_Cursors[2];       /* window.cursors */
extern CellAnimation *gOv000_WindowButtons[WINDOW_BUTTONS];      /* window.buttons */
extern Label gOv000_Story_WindowLabel;                   /* window.label */
extern char gOv000_Story_ChoicesCopy[];                  /* window.choicesCopy */
extern Ov000Button gOv000_BackButtons[BACK_BUTTONS];       /* window.backButton */
extern TextState gOv000_Story_TextState;               /* window.textState */
/* Where the letters are in the layer when textTiles is 0 */
#define NAME_TILES 0x20
#define TEXT_TILES 0x4a0
extern int Layer_GetMappingOfEngine(int engine);           /* how much larger than 32 bytes the steps of the
                                                 * sprite tiles are, as a shift */
#define SOUND_NEXT 0x9b
#define WINDOW_DOWN SCROLL_Y(-64)               /* scrolling: the window is 64 pixels lower */
extern void Ov000_SetCursorSounds(u32 kind);
extern void Ov000_SetWindowStyle(u32 style);
extern u32 Ov000_GetWindowStyle(void);
extern u32 Ov000_GetTimeBarHeight(void);
extern u32 Ov000_IsWindowOpen(void);
extern u32 Ov000_IsTextRunning(void);
extern int Ov000_IsTextDone(void);
extern int Ov000_HasTextLeft(void);
extern void Ov000_StartWindowWave(int width, int frames);
extern void Ov000_SetMenuLoader(void (*load)(int size));
extern int Ov000_IsWindowMoving(void);
extern void Ov000_CloseMenu(void);
extern void Ov000_DrawChosenLabel(int choice);
extern void func_ov000_021ac730(int value);
extern int func_ov000_021ac754(void);
extern void Ov000_LoadWindowFrame(int first);
extern int Ov000_LoadWindowGraphics(void);
extern void Ov000_SetWindowOpen(u32 open);
extern void Ov000_ShowWindow(void);
extern void Ov000_HideWindow(void);
extern void Ov000_AddCursorSprite(int cursor, int frame, int priority, int order, Point *position,
    int mode);
extern void Ov000_AddButtonSprite(int button, int frame, int priority, int order, Point *position,
    int mode);
extern void Ov000_LoadMenuGraphics(int size);
extern void Ov000_LoadMenuGraphicsOnBg0(int size);
extern void Ov000_RunMenuLoader(int size);
extern int Ov000_GetTextLength(signed char *text);
extern void Ov000_DrawName(char *name);
extern void Ov000_DrawMenu(char *heading, char *choices);
extern void Ov000_ReadTextKeys(void);
extern void Ov000_MoveMenuCursor(void);
extern void Ov000_DrawMenuCursor(u32 choice);
extern void Ov000_PlayCursorSound(void);
extern void Ov000_ReadMenuInput(void);
extern void Ov000_UpdateMenu(void);

/* The pictures for wipes, by pattern. */
#define WIPE_PATTERNS 6
typedef struct {
    const char *paths[WIPE_PATTERNS];
} WipeFiles;
extern const WipeFiles gOv000_WipeFiles;

#endif /* GAME_OV000_STORY_H_ */
