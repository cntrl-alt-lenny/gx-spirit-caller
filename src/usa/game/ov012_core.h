/* game/ov012_core.h: overlay 12, the player's room.
 *
 * The lower screen shows the room with six objects to touch: the door, the duel disk (the duelist
 * menu), the chest (the closet), the bed, the PDA and the computer. Some open a menu first; the bed
 * saves or ends the day with a script, the others end the scene, and SharedState.result and choice
 * tell the next one what was chosen. The scene runs on top of overlay 0, which has the window, the
 * menus, the scripts and the fades.
 *
 * Here the main engine has the lower screen. The files are in /MyRoom; the table of scenes in main
 * (gSceneTable) calls the scene "ROOM". The code can also show a map (VIEW_MAP, files in /map),
 * but nothing sets that view. */
#ifndef GAME_OV012_CORE_H_
#define GAME_OV012_CORE_H_

#include "game/card_files.h"
#include "ov000_core.h"
#include <nitro/g3.h>
#include <nnsys/g3d_glb.h>
#include <nnsys/gfd.h>

/* Texts of the game. */
enum {
    TEXT_THIS_IS_YOUR_ROOM = 0x515,
    TEXT_OBJECTS = 0x516,           /* + OBJECT_... */
    TEXT_ROOM_HEADINGS = 0x51d,     /* "Bed", "Duelist Menu", ... */
    TEXT_ROOM_CHOICES = 0x521,      /* "Save\nSleep", ... */
    TEXT_AUTOSAVE = 0x525,          /* "Switching to autosave during Computer Menu. Ok?" */
    TEXT_AUTOSAVE_HEADING = 0x526,  /* "Ok?" */
    TEXT_OK_CANCEL = 0x527
};

/* The objects. The colours of the hit map have the same numbers. */
enum {
    OBJECT_NONE, OBJECT_DOOR, OBJECT_DISK, OBJECT_CHEST, OBJECT_BED, OBJECT_PDA, OBJECT_COMPUTER
};
#define OBJECTS 6

/* What the menus return. */
enum { BED_SAVE = 1, BED_SLEEP };
enum { PDA_RECORDS = 1, PDA_MAIL };
enum { AUTOSAVE_OK = 1 };

enum { SOUND_DOOR = 0x53, SOUND_MAIL = 0xc6 };
#define MUSIC_ROOM 0x23
#define PICTURE_ROOM 0x10           /* for Ov000_SetBackground */

enum { VIEW_ROOM, VIEW_MAP };       /* Room.view */

/* Room.step */
enum {
    STEP_START,
    STEP_CHOOSE,
    STEP_OPEN,                      /* the outline of the object blinks first */
    STEP_AUTOSAVE,                  /* the question before the computer menu */
    STEP_MENU,
    STEP_FADE_OUT,
    STEP_MAIL,                      /* the mail button was chosen */
    STEP_SCRIPT,
    STEP_STORY,                     /* a script of the story at the start */
    STEP_MENU_AGAIN                 /* back from a scene that a menu had started */
};
#define OPEN_FRAMES 30
#define MAIL_FRAMES 30
#define MAIL_SOUND_DELAY 60

/* Room.redraw */
enum { REDRAW_NONE, REDRAW, REDRAW_AT_ONCE };

#define BUTTONS 1                   /* only the mail */
#define MENU_ICONS 4

typedef struct {
    u8 x, y;
} BytePoint;

typedef struct {
    char pad000[0x70];
    Allocator allocator;            /* 0x070 */
    AnimationBank *weekdayAnimations;       /* 0x080: loaded, but not drawn here */
    CellBank *weekdayCells;
    CellAnimation *weekdaySprites[7];
    void *weekdayLoaded[2];         /* 0x0a4 */
    AnimationBank *animations[3];   /* 0x0ac: room, person, map button */
    CellBank *cells[3];
    CellAnimation *sprites[10];     /* 0x0c4: of the room; ANIMATION_... */
    CellAnimation *personSprites[3];        /* this and the next one: not drawn here */
    CellAnimation *mapButtonSprites[8];
    void *loaded[2];                /* 0x118 */
    void *personLoaded[2];
    void *mapButtonLoaded[2];
    Ov000Button buttons[BUTTONS];   /* 0x130 */
    Ov000Button *buttonList[BUTTONS];
    int scrollX, scrollY;           /* 0x148 */
    char pad150[4];
    CurvePath *unusedPath;         /* 0x154: freed at the end; not set here */
    char pad158[4];
    int view;                       /* 0x15c */
    u32 object : 4;                 /* 0x160: OBJECT_, the chosen one */
    u32 mapObject : 4;              /* the same on the map */
    u32 unk160 : 16, : 8;
    u32 outline : 8;                /* 0x164: 0, or how long the outline has been blinking */
    u32 mailTimer : 8, : 16;
    u32 : 16, step : 8, : 8;        /* 0x168 */
    u32 shownObject : 8;            /* 0x16c: the one with a highlight; 255: not drawn yet */
    u32 : 8;
    u32 redraw : 2;                 /* REDRAW_ */
    u32 mailSoundDelay : 8;
    u32 newMail : 1;                /* since the last visit */
    u32 : 5;
    char pad170[4];
    BytePoint icons[MENU_ICONS];    /* 0x174: beside the choices of the computer menu */
    u8 *hitMapTiles;                /* 0x17c */
    void *hitMap;                   /* the file */
    void *highlight;                /* 0x184: a picture for the next vertical blank */
    char pad188[8];
    char unk190[0xc8];              /* for Ov000_ResetOwnerAndFreePath */
    Camera camera;                  /* 0x258 */
    Camera camera2;                 /* 0x3a0 */
    CurvePath *cameraPath;         /* 0x4e8 */
    char pad4ec[0x24];
} Room;                             /* 0x510 bytes */
/* The overlay ends on a 32-byte boundary. Only the room itself is cleared. */
typedef struct {
    Room room;
    u8 padding[20];
} RoomStorage;

extern RoomStorage gOv012_Room;

/* The animations of Room_Obj: an outline for each object, and more. */
enum {
    ANIMATION_MAIL_BUTTON = 6, ANIMATION_MAIL_BUTTON_CHOSEN,
    ANIMATION_ICON_WIRELESS, ANIMATION_ICON_WIFI
};
/* Values for Ov012_AddSprites. */
#define FRAME_RUNNING -1            /* the animation runs */

extern SceneStep gOv012_RoomSteps[];

/* The mail button, in four variables: frames as in Ov000Button. */
typedef struct {
    u8 animation, frame;
} ButtonAnimation;
#define BUTTONS 1
extern const ButtonAnimation gOv012_ButtonAnimations[6];    /* only the first is known to be used */
extern const u16 gOv012_ButtonPositions[BUTTONS][2];
extern int (*const gOv012_ButtonCallbacks[BUTTONS])(Ov000Button *button);

/* By object, from OBJECT_DOOR on. */
typedef struct {
    BytePoint points[OBJECTS];
} OutlinePositions;
extern const OutlinePositions gOv012_OutlinePositions;
typedef struct {
    u8 animations[OBJECTS];
} OutlineAnimations;
typedef struct {
    u16 sizes[BUTTONS][2];          /* width and height */
    int unk04[3];
    OutlineAnimations outlines;     /* 0x10 */
    u8 unk16[6];
    int unk1c[2];
} ButtonSizes;                      /* 0x24 bytes */
extern const ButtonSizes gOv012_ButtonSizes;
typedef struct {
    u8 next[OBJECTS][4];            /* up, down, right, left */
} NextObjects;
extern const NextObjects gOv012_NextObjects;
typedef struct {
    signed int size : 8;            /* as for Ov000_OpenMenu; -1: no menu */
    signed int heading : 8;         /* TEXT_ROOM_HEADINGS + this */
    signed int choices : 8;         /* TEXT_ROOM_CHOICES + this */
    signed int : 8;
} RoomMenu;
extern const RoomMenu gOv012_ObjectMenus[];

/* Files. The first path is for the room, the others for places of the map; the highlights are by
 * object, from the door on. */
typedef struct {
    const char *paths[6];
} RoomPaths;
extern const RoomPaths gOv012_HitMapPaths, gOv012_HighlightPaths, gOv012_BackgroundPaths;
typedef struct {
    const char *paths[5][8];
} MapPicturePaths;
extern const MapPicturePaths gOv012_MapPicturePaths;
typedef struct {
    SpriteFiles files[3];           /* room, person, map button */
} RoomSpriteFiles;
typedef struct {
    RoomSpriteFiles sprites;
    char *unused[14];               /* a 3D model with its animations, and an empty path */
} RoomFiles;
extern const RoomFiles gOv012_RoomFiles;
typedef struct {
    SpriteFiles weekday;
    RoomPaths walkMaps;
} RoomWeekdayFiles;

extern const RoomWeekdayFiles gOv012_WeekdayFiles;

#define CAMERA_POINTS 4
typedef struct {
    Vec3 points[CAMERA_POINTS];
} CameraPoints;
extern const CameraPoints gOv012_CameraPoints;

/* Scripts: the player cannot go out, saves, sleeps, cannot sleep (four of them), cannot sleep
 * yet. */
extern char gOv012_PathNoGoOut[], gOv012_PathSave[], gOv012_PathSleep[];
extern char gOv012_PathNoSleepFormat[], gOv012_PathNoSleepYet[];

extern CardFiles gOv012_GameText;     /* the loaded texts of the game */

/* The steps, in order. */
extern int Ov012_InitRoom(void);
extern int Ov012_StartRoom(void);
extern int Ov012_UpdateRoom(void);
extern int Ov012_FinishRoom(void);

extern void Ov012_FreeRoom(void);
extern void Ov012_FadeOut(int white);
extern void Ov012_OnVBlank(void);
extern int Ov012_MoveCamera(u16 *timer);
extern void Ov012_InitCameras(void);
extern void Ov012_DrawOutline(void);
extern void Ov012_LoadHitMap(void);
extern void Ov012_FreeHitMap(void);
extern int Ov012_GetObjectAt(int x, int y);
extern void Ov012_ShowObjectPicture(int atOnce);
extern void Ov012_UpdateChosenObject(void);
extern void Ov012_LoadHighlight(void);
extern void Ov012_LoadBackground(int view);
extern void Ov012_AddSprites(int animation, int frame, int priority, int order, int *position,
    int mode);
extern Ov000Button *Ov012_GetPressedButton(void);
extern int Ov012_DrawMailButton(Ov000Button *button);
extern void Ov012_ReadInput(void);
extern void Ov012_DrawMenuIcons(void);
extern void Ov012_PlaceMenuIcons(int size, int menu);

extern u32 SysWork_GetTime(void);                 /* the time of the day, up to 255 */
#define TIME_END_OF_DAY 255
extern int SysWork_CanSleep(void);                 /* the player can go to sleep */
extern int Mail_TakeNew(void);                 /* new mail that was not announced yet */
extern int Mail_HasUnread(void);                 /* mail that was not read */
struct GraphicsFile;
extern char *GraphicsFile_GetBackgroundTiles(struct GraphicsFile *file);           /* the tiles of a background file */

/* Random numbers */
extern struct {
    unsigned long long state, multiplier, increment;
} gRandom;

#endif /* GAME_OV012_CORE_H_ */
