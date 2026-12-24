/* game/ov000_core.h: overlay 0, the story base: event scripts, portraits, menus.
 *
 * The scenes that run on top of it (the player's room, Duel Academy, the map) call these functions.
 * Overlay 12, the player's room, uses this header; ov013_core.h has its own copy of most of it. */
#ifndef GAME_OV000_CORE_H_
#define GAME_OV000_CORE_H_

#include "scene2d.h"

/* Screens are 0 (main engine) and 1. */
extern void func_ov000_021ab21c(void);          /* starts what is below, up to func_..._021ab8f8 */
extern void func_ov000_021ab4bc(int screen, int planes);    /* shows layers */
extern void func_ov000_021ab4ec(int screen, int planes);    /* hides layers */
/* The brightness of some layers, -16 (black) to 16 (white). */
extern void func_ov000_021ab520(int screen, int planes);
extern void func_ov000_021ab5ac(int screen, int brightness);
extern void func_ov000_021ab6ec(int white, int frames);     /* fades in */
extern void func_ov000_021ab740(int white, int frames);     /* fades out */
extern int func_ov000_021ab6cc(void);           /* the fade is over */
extern void func_ov000_021ab8b4(int screen);    /* no effect of the layers any more */
extern void func_ov000_021ab8f8(void);          /* writes all that to the registers */

/* The camera of a 3D view. The functions work on the one that was chosen last. */
typedef struct {
    s32 x, y, z;
} Vec3;                             /* 12 fraction bits */
typedef struct {
    char pad000[0x148];
} Camera;
/* Called once a frame while the camera moves; timer counts the move down. */
typedef int (*CameraCallback)(u16 *timer);
extern void func_ov000_021aa4b4(Camera *camera);            /* chooses one */
extern void func_ov000_021aa4c4(int mode, int flag);        /* sets it up */
extern void func_ov000_021aa4a0(CameraCallback callback);
extern void func_ov000_021aa898(int x, int y, int z);       /* where it is */
extern void func_ov000_021aa9cc(int x, int y, int z);       /* what it looks at */
extern void func_ov000_021aaa20(Vec3 target, Vec3 position);    /* both */

/* A path through points. */
typedef struct CameraPath CameraPath;
extern void func_ov000_021b3744(CameraPath **path);         /* makes one */
extern void func_ov000_021b3754(CameraPath *path, Vec3 point, int time);        /* adds a point */
extern void func_ov000_021b3774(CameraPath *path, int mode);                    /* finishes it */
extern void func_ov000_021b37f8(Vec3 *point, const CameraPath *path, int time); /* a point of it */
extern void func_ov000_021b3810(CameraPath *path);          /* frees it */

/* A button on the touch screen. */
enum { BUTTON_PRESSED = 1 };        /* state */
typedef struct Ov000Button {
    u32 active : 1;                 /* takes input */
    u32 shown : 1;
    u32 chosen : 1;                 /* the pen was lifted from it */
    u32 state : 4;
    u32 x : 9, y : 9, : 7;
    u32 width : 8, height : 8;
    u32 animation : 8;
    s32 frame : 8;                  /* -1: the animation runs */
    u32 id : 8, : 24;               /* 0x08: the rest is used for the touch input */
    int unk0c;
    int (*draw)(struct Ov000Button *button);
} Ov000Button;                      /* 0x14 bytes */
extern void func_ov000_021ac478(Ov000Button *button, u32 x, u32 y, u32 width, u32 height);
extern void func_ov000_021ac508(Ov000Button *button, int animation, int frame);
extern void func_ov000_021ac530(Ov000Button *button, int (*draw)(Ov000Button *button));
extern void func_ov000_021ac538(Ov000Button *button, u32 active);
extern void func_ov000_021ac560(Ov000Button *button, u32 shown);
extern void func_ov000_021ac578(Ov000Button *button);       /* touch input */
extern void func_ov000_021ac72c(Ov000Button *button);       /* draws it */
extern u32 func_ov000_021ac760(Ov000Button *button);        /* chosen */
extern int func_ov000_021ac7a8(Ov000Button *button);        /* pressed */

/* The window for texts and the menus in it. */
extern void func_ov000_021ace84(u32 value);
extern void func_ov000_021acebc(void);
extern int func_ov000_021ad3e8(void);
extern void func_ov000_021adb70(void);
extern void func_ov000_021adb9c(void);          /* both clear tiles of the window */
extern void func_ov000_021adbdc(void);
extern void func_ov000_021adc30(u32 value);
extern void func_ov000_021add44(char *text, int unk1);      /* a text in the window */
extern int func_ov000_021add24(char *text, int size, int width);    /* x of a text in the middle */
extern char *func_ov000_021adf18(char *text, int line, char *dest); /* copies one line */
extern void func_ov000_021aed18(u32 value);
extern void func_ov000_021af338(u32 value);
extern void func_ov000_021af368(int value);
extern void func_ov000_021af3d0(u32 value);
extern void func_ov000_021af4bc(void);

/* Opens a menu with 2 + size choices, in one text with line breaks. */
extern void func_ov000_021ae394(u32 size, char *heading, char *choices, u32 mode);
extern void func_ov000_021ae42c(u32 choice);    /* puts the cursor there */
extern int func_ov000_021ae48c(void);           /* the player has chosen */
extern u32 func_ov000_021ae4ac(void);           /* the choice from 1; 0: back */
extern u32 func_ov000_021ae4c4(void);           /* the phase of the menu */
enum { MENU_PHASE_READY = 4 };

/* Where the lines of the menus are, by size. */
#define MENU_LINES 4
typedef struct {
    short x, y, width, height;
} MenuLine;
typedef struct {
    MenuLine heading;
    MenuLine choices[MENU_LINES];
} MenuLayout;
extern const MenuLayout data_ov000_021b56b4[];

/* The picture on the upper screen, /BustupBG/b_bg*. */
extern void func_ov000_021af4d8(int variant, int picture, int partOfDay);   /* fades over to it */
extern void func_ov000_021af560(int variant, int picture, int partOfDay);   /* at once */

/* The work of the game system; only what these scenes use. */
typedef struct {
    char pad000[0x900];
    u32 : 9;                        /* 0x900 */
    u32 keepMusic : 2;
    u32 noFade : 1;                 /* scenes start and end without a fade */
    u32 : 12;
    u32 staysUp : 1;                /* a guess: no sleep tonight, because of the story */
    u32 : 7;
} SystemWork;
#define SYSTEM_WORK() ((SystemWork *)GetSystemWork())

/* Scripts */
extern void func_ov000_021b1200(void);          /* starts them */
extern void func_ov000_021b12a4(int script);    /* runs one */
extern void func_ov000_021b13b8(const char *path);          /* loads and runs one */
extern int func_ov000_021b142c(void);           /* no script runs */
extern void func_ov000_021b1ab4(void);          /* one frame of the script and the window */
extern char *func_ov000_021b1e40(char *text);   /* a copy with the names filled in */
extern void func_ov000_021b282c(int value);     /* which scene there is: 1 the room */

extern void func_ov000_021aae54(void);
extern void func_ov000_021aae70(void);
extern void func_ov000_021aaec4(void *unk0);    /* frees the path at 0x50 of it */
extern void func_ov000_021b0b44(void);          /* in the vertical blank */
extern void func_ov000_021b2420(void);          /* the same */

/* Of main: what the story does next */
extern int func_0201be98(void);                 /* not 0: the story goes on here */
extern int func_0201bf4c(void);                 /* the same; the difference is not known */
extern void func_0201c6a0(void);                /* prepares its script */
extern int *func_02018b94(void);                /* and here it is */
extern int func_02018b48(void);                 /* not 0: another scene follows, like a duel */
extern void func_0201b7fc(void);
extern void func_0201c198(int value);
extern int func_020139b4(void);                 /* the part of the day: 0 to 2 */
extern void func_020018d4(int fonts);           /* loads fonts, one bit for each */

/* 0x40 of these flags is not known. */
extern struct {
    char pad000[0x140];
    u32 flags;
} data_ov000_021c73e4;

/* The main 3D engine */
#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)

#endif /* GAME_OV000_CORE_H_ */
