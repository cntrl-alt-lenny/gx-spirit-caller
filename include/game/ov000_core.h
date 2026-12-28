/* game/ov000_core.h: overlay 0, the story base: event scripts, portraits, menus.
 *
 * The scenes that run on top of it (the player's room, Duel Academy, the map) call these
 * functions. Overlays 11 (the map) and 12 (the player's room) use this header; ov013_core.h has
 * its own copy of most of it. */
#ifndef GAME_OV000_CORE_H_
#define GAME_OV000_CORE_H_

#include "ov000_curve.h"
#include "scene2d.h"

/* The two screens: 0 is the main engine and 1 the sub engine. These functions only note what is
 * wanted; Ov000_UpdateScreens writes it to the registers. Planes are PLANE_... bits. */
#define PLANE_BACKDROP 32
#define PLANES_AND_BACKDROP 63
extern void Ov000_InitScreens(void);
extern void Ov000_ShowPlanes(int screen, int planes);
extern void Ov000_HidePlanes(int screen, int planes);
/* The brightness of some planes, -16 (black) to 16 (white). With all planes it is that of the whole
 * screen, and the blending below goes on. */
extern void Ov000_AddBrightPlanes(int screen, int planes);
extern void Ov000_RemoveBrightPlanes(int screen, int planes);
extern void Ov000_SetBrightness(int screen, int brightness);
/* Blends the planes `first` with those of `second` that are behind them; weights are 0 to 16. */
extern void Ov000_AddBlendPlanes(int screen, int first, int second);
extern void Ov000_RemoveBlendPlanes(int screen, int first, int second);
extern void Ov000_SetBlendWeights(int screen, int first, int second);
extern void Ov000_FadeIn(int white, int frames);    /* from black or white, both screens */
extern void Ov000_FadeOut(int white, int frames);
extern int Ov000_IsFadeOver(void);
extern void Ov000_StopEffect(int screen);       /* neither brightness nor blending of planes */
extern void Ov000_UpdateScreens(void);

/* The camera of a 3D view. The functions work on the one that was chosen last. */
typedef struct {
    s32 x, y, z;
} Vec3;                             /* 12 fraction bits */
typedef struct {
    Vec3 position, target, up;
    char pad24[0x30];
} CameraView;                       /* 0x54 bytes */

/* What the camera follows from. */
enum {
    CAMERA_AROUND_TARGET,           /* the position follows from target, angles and distance */
    CAMERA_FROM_POSITION,           /* the target follows from position, angles and distance */
    CAMERA_FROM_POSITION_2,
    CAMERA_BY_CALLBACK,             /* the same, and a callback moves it */
    CAMERA_FREE                     /* position and target are set; a callback moves it */
};

/* Called once a frame while the camera moves; timer counts the move down. */
typedef int (*CameraCallback)(u16 *timer);
typedef struct Camera {
    int fovySin, fovyCos;           /* of the field of view */
    int aspect, nearClip, farClip;
    int unk14, unk18, unk1c, unk20; /* a guess: the edges of the screen in pixels */
    CameraView view;                /* 0x24 */
    CameraView viewStart;           /* 0x78: a move goes from here */
    CameraView viewDelta;           /* 0xcc: this far */
    int distance, distanceStart, distanceDelta;     /* 0x120: from position to target */
    short angleX, angleY, angleZ;   /* 0x12c: 0x10000 is a turn */
    short angleXStart, angleYStart, angleZStart;
    short angleXDelta, angleYDelta, angleZDelta;
    u16 timer;                      /* 0x13e: 256 to 0; 0: no move */
    union {
        struct {
            int mode : 4;           /* CAMERA_... */
            u32 unk140_4 : 2;       /* the first argument of Ov000_InitCamera */
            u32 unk140_6 : 3;
            u32 unk140_9 : 1;       /* the second one */
        };
        u32 flags;                  /* the scenes set 0x40 in every frame */
    };
    CameraCallback callback;        /* 0x144 */
} Camera;                           /* 0x148 bytes */
extern Camera *gOv000_Camera;       /* the chosen one */
extern Camera gOv000_DefaultCamera; /* Ov000_InitCamera takes it when none was chosen */
extern void Ov000_ChooseCamera(Camera *camera);
extern void Ov000_InitCamera(int unk140_4, int unk140_9);
extern void Ov000_SetCameraCallback(CameraCallback callback);
extern void Ov000_SetCameraMode(int mode);
extern void Ov000_SetCameraAngles(int x, int y, int z);
extern void Ov000_SetCameraPosition(int x, int y, int z);
extern void Ov000_SetCameraTarget(int x, int y, int z);
extern void Ov000_SetCameraView(Vec3 target, Vec3 position);

/* A list of memory blocks, which stays empty. */
extern void Ov000_ClearBlockList(void);
extern void Ov000_FreeBlockList(void);

/* A path through points, as smooth curves between them. Overlay 12 moves the camera on one, and
 * overlay 11 the player. */
typedef struct {
    Vec3 position;
    Vec3 tangent;                   /* how fast and where to it goes here */
    int duration;                   /* to the next point */
} PathPoint;                        /* 0x1c bytes */
typedef struct {
    PathPoint *points;
    int duration;                   /* of all */
    int count, capacity;
    u32 hasTangents : 1;
} CurvePath;
enum { PATH_PLAIN, PATH_SMOOTH, PATH_SMOOTH_SCALED };       /* for Ov000_FinishPath */
extern void Ov000_InitPath(CurvePath **path, int capacity); /* an empty one, new or not */
extern void Ov000_CreatePath(CurvePath **path);             /* for 32 points */
/* `duration` is that of the way from the point before. */
extern void Ov000_AddPathPoint(CurvePath *path, Vec3 point, int duration);
extern void Ov000_FinishPath(CurvePath *path, int mode);    /* finds the tangents, PATH_... */
/* A point of the path; `time` goes from 0 to FX(1). */
extern void Ov000_GetPathPoint(Vec3 *point, const CurvePath *path, int time);
extern int Ov000_GetPathLength(CurvePath *path, short start, short end, short step);
extern void Ov000_FreePath(CurvePath *path);
extern void Ov000_ResetOwnerAndFreePath(void *owner);   /* frees the path at 0x50 of it */

/* A button on the touch screen, a rectangle or, with height 0, a circle. */
enum { BUTTON_IDLE, BUTTON_PRESSED };       /* state */
typedef struct Ov000Button {
    u32 active : 1;                 /* takes input */
    u32 shown : 1;
    u32 chosen : 1;                 /* the pen was lifted from it */
    u32 state : 4;
    u32 x : 9, y : 9, : 7;
    u32 width : 8, height : 8;
    u32 animation : 8;
    s32 frame : 8;                  /* -1: the animation runs */
    u32 id : 8, : 8;                /* 0x08 */
    u32 held : 1;                   /* the pen came down on it */
    u32 penOn : 1;                  /* and has not left it since */
    u32 cleared : 1;                /* the choice was taken back */
    u32 : 13;
    int unk0c;
    int (*draw)(struct Ov000Button *button);
} Ov000Button;                      /* 0x14 bytes */
extern void Ov000_InitButton(Ov000Button *button, u32 x, u32 y, u32 width, u32 height);
extern void Ov000_SetButtonAnimation(Ov000Button *button, int animation, int frame);
extern void Ov000_SetButtonDraw(Ov000Button *button, int (*draw)(Ov000Button *button));
extern void Ov000_SetButtonActive(Ov000Button *button, u32 active);
extern u32 Ov000_IsButtonActive(Ov000Button *button);
extern void Ov000_ShowButton(Ov000Button *button, u32 shown);
extern void Ov000_UpdateButton(Ov000Button *button);        /* touch input */
extern void Ov000_DrawButton(Ov000Button *button);
extern u32 Ov000_IsPenOnButton(Ov000Button *button);
extern u32 Ov000_IsButtonChosen(Ov000Button *button);
extern void Ov000_ClearButtonChosen(Ov000Button *button);
extern void Ov000_SetButtonChosen(Ov000Button *button, u32 chosen);
extern int Ov000_IsButtonPressed(Ov000Button *button);
extern void Ov000_SetButtonState(Ov000Button *button, u32 state);

/* The window for texts and the menus in it. */
extern void Ov000_HideTimeBar(u32 hidden);          /* before the window is loaded */
extern void Ov000_InitWindow(void);
extern int Ov000_OpenWindow(void);
extern void Ov000_RunWindowFree(void);
extern void Ov000_ClearName(void);          /* both clear tiles of the window */
extern void Ov000_ClearText(void);
extern void Ov000_SetNameColour(u32 colour);
extern void Ov000_DrawText(char *text, int waits);      /* a text in the window */
extern int Ov000_FindCentredX(char *text, int size, int width);     /* x of a text in the middle */
extern char *Ov000_CopyLine(char *text, int line, char *dest);      /* copies one line */
extern void Ov000_ShowFinger(u32 shown);        /* an icon that asks to touch something */
extern void Ov000_SetMenuPlanes(u32 planes);
extern void Ov000_SetMenuTiles(int tiles);          /* where the letters go */
extern void func_ov000_021af3d0(u32 value);
extern void Ov000_ClearBackground(void);

/* Opens a menu with 2 + size choices, in one text with line breaks. */
/* `back`: 1 has a button to go back, with 0 the player has to choose. */
extern void Ov000_OpenMenu(u32 size, char *heading, char *choices, u32 back);
extern void Ov000_SetMenuChoice(u32 choice);    /* puts the cursor there */
extern int Ov000_IsMenuDone(void);              /* the player has chosen */
extern u32 Ov000_GetMenuChoice(void);           /* the choice from 1; 0: back */
extern u32 Ov000_GetMenuPhase(void);            /* the phase of the menu */
enum {
    MENU_PHASE_NONE, MENU_PHASE_STARTS, MENU_PHASE_LOADS, MENU_PHASE_OPENS, MENU_PHASE_READY,
    MENU_PHASE_CHOSEN, MENU_PHASE_CLOSES, MENU_PHASE_CLOSED, MENU_PHASE_DONE
};

/* Where the lines of the menus are, by size. */
#define MENU_LINES 4
typedef struct {
    short x, y, width, height;
} MenuLine;
typedef struct {
    MenuLine heading;
    MenuLine choices[MENU_LINES];
} MenuLayout;
extern const MenuLayout gOv000_MenuLayouts[];

/* The picture on the upper screen, /BustupBG/b_bg*. */
extern void Ov000_ChangeBackground(int variant, int picture, int partOfDay);    /* fades to it */
extern void Ov000_SetBackground(int variant, int picture, int partOfDay);   /* at once */

/* The work of the game system; only what these scenes use. */
typedef struct {
    char pad000[0x8e0];
    u32 storyChosen : 1, : 31;      /* what comes next in the story is settled */
    char pad8e4[4];
    u32 firstSpirit : 8;            /* 0x8e8: the script command GetFirstSpirit gives it */
    u32 allIcons : 1;               /* a guess: the map shows the icon of every duelist it can */
    u32 : 2;
    u32 mapMusic : 8;               /* not 0: the music of the map */
    u32 showWindow : 1;             /* the script of the story starts with the window */
    u32 hideWindow : 1;             /* or without it */
    u32 : 11;
    char pad8ec[0xc];
    u32 : 12;                       /* 0x8f8 */
    u32 northOpen : 1;              /* the upper part of the area North of the map */
    u32 : 19;
    char pad8fc[4];
    u32 : 9;                        /* 0x900 */
    u32 keepMusic : 2;
    u32 noFade : 1;                 /* scenes start and end without a fade */
    u32 noWindow : 1;               /* the window for texts stays closed: command StopMapWin */
    u32 : 11;
    u32 staysUp : 1;                /* a guess: no sleep tonight, because of the story */
    u32 : 7;
} SystemWork;
#define SYSTEM_WORK() ((SystemWork *)GetSystemWork())

/* Scripts */
extern void Ov000_InitScripts(void);            /* starts them */
extern void Ov000_StartScript(void *code);    /* runs one */
extern void Ov000_RunScriptFile(const char *path);          /* loads and runs one */
extern int Ov000_IsScriptDone(void);            /* no script runs */
extern void Ov000_UpdateStory(void);            /* one frame of the script and the window */
extern char *Ov000_FillInNames(char *text);     /* a copy with the names filled in */
enum { STORY_PLACE_MAP, STORY_PLACE_ROOM, STORY_PLACE_ACADEMY };
extern void Ov000_SetPlace(u32 place);          /* which scene there is */

extern void Ov000_SendGraphics(void);           /* in the vertical blank */
extern void Ov000_SendPortraits(void);          /* the same */

/* Of main: what the story does next */
extern int Story_GetEventState(void);                 /* not 0: the story goes on here */
extern int StoryEvent_HasPendingEvent(void);                 /* the same; the difference is not known */
extern char *Story_PrepareScript(void);               /* prepares its script */
/* What a script talks about, at 0x810 of the work of the game system */
typedef struct {
    void *script;
    int nextScene;                  /* not 0: another scene follows; 1: a duel */
    int chapterScript;              /* the number of the script of the chapter that comes next */
    u32 trigger : 4, : 28;          /* 0x0c: 3 starts in the academy, 4 and 8 in the room */
    u32 flags;                      /* SCRIPT_FLAG_ */
    u32 duelist : 8, : 6;           /* 0x14 */
    u32 ownCard : 16, : 2;          /* cards and pack that a text can name */
    u32 yourCard : 16, yourPack : 8, : 8;   /* 0x18 */
    u32 place : 8;                  /* 0x1c: of the map, PLACE_ + PLACE_NUMBER */
    u32 duelPlace : 8, duelKind : 5, : 11;
} ScriptWork;                       /* 0x20 bytes */
/* A duel follows: a guess, because the map sets duelist and place with these two. */
#define SCRIPT_FLAG_100 0x100
#define SCRIPT_FLAG_200 0x200
extern ScriptWork *SysWork_GetStoryEvent(void);
#define SCRIPT_WORK() SysWork_GetStoryEvent()
#define TRIGGER_ACADEMY 3
extern u32 StoryEvent_GetTrigger(ScriptWork *event);     /* its trigger */
extern void SysWork_SetNextScene(int scene);           /* sets nextScene */
extern int SysWork_GetNextScene(void);                 /* not 0: another scene follows, like a duel */
extern void func_0201b7fc(void);
extern void StoryEvent_SetTrigger(int trigger);
extern int SysWork_GetPartOfDay(void);                 /* the part of the day: 0 to 2 */
extern void Text_LoadFonts(int mask);           /* loads fonts, one bit for each */

/* The main 3D engine */
#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)

#endif /* GAME_OV000_CORE_H_ */
