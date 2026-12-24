/* game/ov013_core.h: overlay 13, Duel Academy.
 *
 * The player chooses where to go (store, classroom and so on), three places on each page of the
 * menu. The upper screen shows a picture of the place, a script runs there, and after that the menu
 * comes back, or the scene ends because of what was chosen in the script. The scene runs on top of
 * overlay 0, which has the windows, the menus, the scripts and the fades.
 *
 * Here the main engine has the lower screen. The scripts are /BSC/*.bysc, the pictures
 * /BustupBG/b_bg*. The table of scenes in main (data_020c4124) calls the scene "Academia".
 *
 * The code was probably made from that of the player's room, overlay 12: some paths, some variables
 * and four steps of Ov013_UpdateAcademy are about the room and have no use here. */
#ifndef GAME_OV013_CORE_H_
#define GAME_OV013_CORE_H_

#include "scene2d.h"
#include <nitro/g3.h>
#include <nnsys/g3d_glb.h>
#include <nnsys/gfd.h>

/* Texts of the game. */
enum {
    TEXT_THIS_IS_YOUR_ROOM = 0x515,
    TEXT_ROOM_HEADINGS = 0x51d,     /* "Bed", "Duelist Menu", ... */
    TEXT_ROOM_CHOICES = 0x521,      /* "Save\nSleep", ... */
    TEXT_THIS_IS_THE_CAMPUS = 0x709,
    TEXT_WHERE_WILL_YOU_GO = 0x70a,
    TEXT_ANOTHER_PLACE = 0x70b,     /* "Go to a different location" */
    TEXT_PLACES = 0x70c             /* + PLACE_... */
};

enum {
    PLACE_STORE,
    PLACE_REFERENCE_ROOM,
    PLACE_CLASSROOM,
    PLACE_CHANCELLORS_OFFICE,
    PLACE_CROWLERS_OFFICE,
    PLACE_INFIRMARY,
    PLACE_OFFICIAL_FIELD,
    PLACE_PRACTICE_FIELD
};
#define PLACES_ON_PAGE 3
#define MENU_CHOICES 4
#define CHOICE_NEXT_PAGE -1

/* The people in the store: func_0201a4a8. */
enum { CLERK_NONE, CLERK_TOME, CLERK_SEIKO, CLERK_SEIKO_LATE };

/* AcademyWork.step */
enum {
    STEP_CHOOSE_PLACE,
    STEP_HIDE_WINDOW,
    STEP_SHOW_PICTURE,
    STEP_ARRIVE,
    STEP_STORY,                     /* a script of the story runs */
    STEP_START_ARRIVAL,             /* the scripts when the player comes */
    STEP_ARRIVAL,
    STEP_START_AFTERWARDS,          /* the scripts after the menu of the place */
    STEP_AFTERWARDS,
    STEP_PLACE_MENU,                /* the script with the menu of the place */
    STEP_HIDE_WINDOW_2,
    STEP_HIDE_PICTURE,
    STEP_BACK_TO_MENU,
    STEP_ROOM_MENU,                 /* this and the next one: from the player's room, no use */
    STEP_ROOM_CHOICE,
    STEP_FADE_OUT,
    STEP_ROOM_WAIT,                 /* and these two */
    STEP_ROOM_SCRIPT
};

/* Something that overlay 0 calls once a frame, if it is active. */
typedef struct Ov000Task {
    u32 flags;
    int unk04, unk08, unk0c;
    void (*callback)(struct Ov000Task *task);
} Ov000Task;                        /* 0x14 bytes */

typedef struct {
    char pad000[0x70];
    Allocator allocator;            /* 0x070: also gOv013_Allocator */
    char pad080[0xa4];
    Ov000Task tasks[1];             /* 0x124 */
    char pad138[4];
    int scrollX, scrollY;           /* 0x13c: of BG1 of both screens */
    char pad144[0xc];
    int unk150;                     /* how to load newBackground */
    u32 roomObject : 4, : 28;       /* 0x154: from the room: bed, closet, ... from 1 */
    u32 timer : 8, waitTimer : 8, storyShown : 1, : 15;     /* 0x158 */
    u32 : 16, step : 8, : 8;        /* 0x15c */
    u32 unk160 : 8, : 24;
    char pad164[4];
    u32 : 16, page : 2, place : 3, : 11;                    /* 0x168 */
    signed char choices[MENU_CHOICES];                      /* 0x16c: PLACE_ or CHOICE_NEXT_PAGE */
    u32 fade : 8, : 24;             /* 0x170: of the picture, from 255 to 0 */
    int scripts;                    /* 0x174: a bit for each script that has to run */
    int script;                     /* 0x178: the next one */
    u32 cameBack : 1, : 31;         /* 0x17c: from a scene that began here, like the shop */
    char pad180[4];
    char menuText[0x84];            /* 0x184: also gOv013_MenuText; the size is not certain */
    void *unk208;                   /* freed at the end; not set here */
    void *newBackground;            /* 0x20c: for the next vertical blank; not set here */
    char pad210[0x388];
} AcademyWork;                      /* 0x598 bytes */

/* gOv013_Work is the second member of gOv013_Scene. The code uses both addresses, and they have to
 * stay as they are to match. A script can also change the place: func_ov000_021b2480 of overlay 0
 * then sets place, fade and step here. */
typedef struct {
    int gameText[15];
    AcademyWork work;               /* 0x3c */
} AcademyScene;
extern AcademyScene gOv013_Scene;
extern AcademyWork gOv013_Work;
extern Allocator gOv013_Allocator;
extern char gOv013_MenuText[];

extern SceneStep gOv013_AcademySteps[];
extern char gOv013_LineBreak[];

/* Scripts: Tome and Seiko in the store, the reference room (open, coming back, closed), a place
 * where nothing happens, and two for the player's room. */
extern char gOv013_PathShopTome[], gOv013_PathShopSeiko[];
extern char gOv013_PathReference[], gOv013_PathReferenceRet[], gOv013_PathReferenceNo[];
extern char gOv013_PathNoEvent[];
extern char gOv013_PathSave[], gOv013_PathSleep[];

/* The two backgrounds, and other files of the room and the map that are not used here. */
typedef struct {
    char *paths[2];
} BackgroundPaths;
typedef struct {
    int unk00[8];
    BackgroundPaths backgrounds;    /* 0x20 */
    int unk28[15];
} AcademyFiles;
extern const AcademyFiles data_ov013_021cb670;

/* The menus of the objects in the player's room. */
typedef struct {
    signed int size : 8;            /* as for func_ov000_021ae288; -1: no menu */
    signed int heading : 8;         /* TEXT_ROOM_HEADINGS + this */
    signed int choices : 8;         /* TEXT_ROOM_CHOICES + this */
    signed int : 8;
} RoomMenu;
typedef struct {
    RoomMenu menus[6];
} RoomMenus;
extern RoomMenus data_ov013_021cb6d4;

/* The steps, in order. */
extern int Ov013_InitAcademy(void);
extern int Ov013_StartAcademy(void);
extern int Ov013_UpdateAcademy(void);
extern int Ov013_FinishAcademy(void);
extern void Ov013_FreeAcademy(void);

extern void Ov013_OnVBlank(void);
extern void func_ov013_021c9f18(void);          /* frees AcademyWork.unk208 */
extern void Ov013_LoadNewBackground(void);
extern void Ov013_LoadBackgrounds(int unk0);
extern void Ov013_ScrollBackgrounds(void);
extern int Ov013_GetPageCount(void);
extern void Ov013_OpenPlaceMenu(int page);
extern int Ov013_GetPlacePicture(int place);
extern void Ov013_GoToPlace(int place, int atOnce);
extern int Ov013_StartPlaceScript(void);

/* The work of the game system; only what this scene uses. */
typedef struct {
    char pad000[0x900];
    u32 places : 8;                 /* 0x900: a bit for each PLACE_ that is open */
    u32 : 1;
    u32 keepMusic : 2;
    u32 noFade : 1;                 /* scenes start and end without a fade */
    u32 : 20;
    u32 preLists;                   /* 0x904: a bit for each time SCRIPT_PRE_LIST has to run */
} SystemWork;
#define SYSTEM_WORK() ((SystemWork *)GetSystemWork())

/* What a script talks about, at 0x810 of the same work. */
typedef struct {
    void *script;
    char pad04[0x14];
    u32 : 16, number : 8, : 8;      /* 0x18 */
} ScriptWork;
extern char *func_02018b60(void);
#define SCRIPT_WORK() ((ScriptWork *)func_02018b60())

extern u32 func_0201aaec(void);                 /* SystemWork.places */
extern int func_0201a4a8(void);                 /* CLERK_... in the store now */
extern int func_0201a7e4(void);                 /* not 0: the reference room is open */
/* The scripts that have to run in the store and in the reference room: 0 when the player comes, 1
 * after the menu of the place. */
extern int func_0201a5c0(int afterwards);
extern u32 func_0201a80c(int afterwards);
extern void func_0201a738(int script, char *path);  /* the path of a script in the store */
extern void func_0201a990(int script, char *path);  /* in the reference room */
extern int func_0201aa60(int script, char *path);   /* one of the two; the definition lacks path */
extern int func_0201a8e0(int bit);              /* gives a card for one of SCRIPT_CL_... */
/* Bits of some scripts that come afterwards, called as in their paths. In the store PRE is a
 * present; in the reference room CL is cleared: a finished tutorial (TT) or duel puzzle (TU). */
enum {
    SCRIPT_PRE_LIST = 0x80,
    SCRIPT_PRE_CARD = 0x100,
    SCRIPT_CL_TT_1 = 0x8000, SCRIPT_CL_TT_2 = 0x10000, SCRIPT_CL_TT_3 = 0x20000,
    SCRIPT_CL_TU_1 = 0x40000, SCRIPT_CL_TU_2 = 0x80000, SCRIPT_CL_TU_3 = 0x100000
};

extern int func_0201be58(void);                 /* not 0: the story goes on here */
extern int func_0201bf0c(void);                 /* the same; the difference is not known */
extern char *func_0201c64c(void);               /* prepares its script */
extern int func_02018b14(void);                 /* not 0: another scene follows, like a duel */
extern void func_02018e54(int duelist, int x, int y);   /* 0 is the player: the place on the map */
extern void func_0201912c(int value);
extern void func_0201960c(u32 place);           /* where the player is now */
#define ACADEMY_FIRST_PLACE 0x75
extern void func_0201c144(int value);
extern int func_02013980(void);                 /* the part of the day: 0 to 2 */
extern void func_020018b4(int fonts);           /* loads fonts, one bit for each */
extern char *STD_ConcatenateString(char *dest, const char *src); /* adds to a string */

/* The main 3D engine: it is set up, but nothing uses it here. */
#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)

/* Overlay 0; 0x40 of these flags is not known. */
extern struct {
    char pad000[0x140];
    u32 flags;
} data_ov000_021c7304;

/* Screens are 0 (main engine, here the lower one) and 1. */
extern void func_ov000_021ab13c(void);          /* starts what is below, up to func_..._021ab818 */
extern void func_ov000_021ab3dc(int screen, int planes);    /* shows layers */
extern void func_ov000_021ab40c(int screen, int planes);    /* hides layers */
extern void func_ov000_021ab4f8(int screen, int planes, int behind);    /* mixes layers */
extern void func_ov000_021ab54c(int screen, int planes, int behind);    /* no longer */
extern void func_ov000_021ab5a8(int screen, int weight, int behindWeight);
extern void func_ov000_021ab60c(int white, int frames);     /* fades in */
extern void func_ov000_021ab660(int white, int frames);     /* fades out */
extern int func_ov000_021ab5ec(void);           /* the fade is over */
extern void func_ov000_021ab818(void);          /* writes all that to the registers */

extern void func_ov000_021aad74(void);
extern void func_ov000_021aad90(void);
extern void func_ov000_021ac64c(Ov000Task *task);   /* calls it */
extern void func_ov000_021acd4c(u32 value);
extern void func_ov000_021acda4(u32 value);
extern void func_ov000_021acddc(void);
extern int func_ov000_021ad308(void);
extern void func_ov000_021ada90(void);
extern void func_ov000_021adb50(u32 value);
extern void func_ov000_021adc64(char *text, int unk1);      /* a text in the window */
/* Opens a menu with 2 + size choices, in one text with line breaks. */
extern void func_ov000_021ae288(u32 size, char *heading, char *choices, u32 mode);
extern int func_ov000_021ae380(void);           /* the player has chosen */
extern u32 func_ov000_021ae3a0(void);           /* the choice from 1; 0: back */
extern void func_ov000_021aec2c(u32 value);
extern void func_ov000_021af24c(u32 value);
extern void func_ov000_021af27c(int value);
extern int func_ov000_021af28c(void);           /* the window still moves */
extern void func_ov000_021af2e4(u32 value);
extern void func_ov000_021af304(void);           /* shows the window */
extern void func_ov000_021af334(void);          /* hides it */
extern void func_ov000_021af3d0(void);
extern void func_ov000_021af474(int unk0, int picture, int partOfDay);  /* a picture of a place */
extern void func_ov000_021b0a58(void);
extern void func_ov000_021b1114(void);          /* starts the scripts */
extern void func_ov000_021b11b8(void *script);  /* runs one */
extern void func_ov000_021b12cc(const char *path);  /* loads and runs one */
extern int func_ov000_021b1340(void);           /* no script runs */
extern void func_ov000_021b19c8(void);          /* one frame of the script and the window */
extern char *func_ov000_021b1d54(char *text);   /* a copy with the names filled in */
extern void func_ov000_021b20ac(int value);
extern void func_ov000_021b2334(void);
extern void func_ov000_021b2740(int value);
extern void func_ov000_021b2760(void);          /* the music for the part of the day */

#endif /* GAME_OV013_CORE_H_ */
