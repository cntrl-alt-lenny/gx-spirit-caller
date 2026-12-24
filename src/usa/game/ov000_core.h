/* game/ov000_core.h: overlay 0, the story base: event scripts, portraits, menus.
 *
 * The scenes that run on top of it (the player's room, Duel Academy, the map) call these functions.
 * Overlay 12, the player's room, uses this header; ov013_core.h has its own copy of most of it. */
#ifndef GAME_OV000_CORE_H_
#define GAME_OV000_CORE_H_

#include "scene2d.h"

/* Screens are 0 (main engine) and 1. */
extern void func_ov000_021ab13c(void);          /* starts what is below, up to func_..._021ab818 */
extern void func_ov000_021ab3dc(int screen, int planes);    /* shows layers */
extern void func_ov000_021ab40c(int screen, int planes);    /* hides layers */
/* The brightness of some layers, -16 (black) to 16 (white). */
extern void func_ov000_021ab440(int screen, int planes);
extern void func_ov000_021ab4cc(int screen, int brightness);
extern void func_ov000_021ab60c(int white, int frames);     /* fades in */
extern void func_ov000_021ab660(int white, int frames);     /* fades out */
extern int func_ov000_021ab5ec(void);           /* the fade is over */
extern void func_ov000_021ab7d4(int screen);    /* no effect of the layers any more */
extern void func_ov000_021ab818(void);          /* writes all that to the registers */

/* The camera of a 3D view. The functions work on the one that was chosen last. */
typedef struct {
    s32 x, y, z;
} Vec3;                             /* 12 fraction bits */
typedef struct {
    char pad000[0x148];
} Camera;
/* Called once a frame while the camera moves; timer counts the move down. */
typedef int (*CameraCallback)(u16 *timer);
extern void func_ov000_021aa3d4(Camera *camera);            /* chooses one */
extern void func_ov000_021aa3e4(int mode, int flag);        /* sets it up */
extern void func_ov000_021aa3c0(CameraCallback callback);
extern void func_ov000_021aa7b8(int x, int y, int z);       /* where it is */
extern void func_ov000_021aa8ec(int x, int y, int z);       /* what it looks at */
extern void func_ov000_021aa940(Vec3 target, Vec3 position);    /* both */

/* A path through points. */
typedef struct CameraPath CameraPath;
extern void func_ov000_021b3658(CameraPath **path);         /* makes one */
extern void func_ov000_021b3668(CameraPath *path, Vec3 point, int time);        /* adds a point */
extern void func_ov000_021b3688(CameraPath *path, int mode);                    /* finishes it */
extern void func_ov000_021b370c(Vec3 *point, const CameraPath *path, int time); /* a point of it */
extern void func_ov000_021b3724(CameraPath *path);          /* frees it */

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
extern void func_ov000_021ac398(Ov000Button *button, u32 x, u32 y, u32 width, u32 height);
extern void func_ov000_021ac428(Ov000Button *button, int animation, int frame);
extern void func_ov000_021ac450(Ov000Button *button, int (*draw)(Ov000Button *button));
extern void func_ov000_021ac458(Ov000Button *button, u32 active);
extern void func_ov000_021ac480(Ov000Button *button, u32 shown);
extern void func_ov000_021ac498(Ov000Button *button);       /* touch input */
extern void func_ov000_021ac64c(Ov000Button *button);       /* draws it */
extern u32 func_ov000_021ac680(Ov000Button *button);        /* chosen */
extern int func_ov000_021ac6c8(Ov000Button *button);        /* pressed */

/* The window for texts and the menus in it. */
extern void func_ov000_021acda4(u32 value);
extern void func_ov000_021acddc(void);
extern int func_ov000_021ad308(void);
extern void func_ov000_021ada90(void);
extern void func_ov000_021adabc(void);          /* both clear tiles of the window */
extern void func_ov000_021adafc(void);
extern void func_ov000_021adb50(u32 value);
extern void func_ov000_021adc64(char *text, int unk1);      /* a text in the window */
extern int func_ov000_021adc44(char *text, int size, int width);    /* x of a text in the middle */
extern char *func_ov000_021ade0c(char *text, int line, char *dest); /* copies one line */
extern void func_ov000_021aec2c(u32 value);
extern void func_ov000_021af24c(u32 value);
extern void func_ov000_021af27c(int value);
extern void func_ov000_021af2e4(u32 value);
extern void func_ov000_021af3d0(void);

/* Opens a menu with 2 + size choices, in one text with line breaks. */
extern void func_ov000_021ae288(u32 size, char *heading, char *choices, u32 mode);
extern void func_ov000_021ae320(u32 choice);    /* puts the cursor there */
extern int func_ov000_021ae380(void);           /* the player has chosen */
extern u32 func_ov000_021ae3a0(void);           /* the choice from 1; 0: back */
extern u32 func_ov000_021ae3b8(void);           /* the phase of the menu */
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
extern const MenuLayout data_ov000_021b55c0[];

/* The picture on the upper screen, /BustupBG/b_bg*. */
extern void func_ov000_021af3ec(int variant, int picture, int partOfDay);   /* fades over to it */
extern void func_ov000_021af474(int variant, int picture, int partOfDay);   /* at once */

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
extern void func_ov000_021b1114(void);          /* starts them */
extern void func_ov000_021b11b8(int script);    /* runs one */
extern void func_ov000_021b12cc(const char *path);          /* loads and runs one */
extern int func_ov000_021b1340(void);           /* no script runs */
extern void func_ov000_021b19c8(void);          /* one frame of the script and the window */
extern char *func_ov000_021b1d54(char *text);   /* a copy with the names filled in */
extern void func_ov000_021b2740(int value);     /* which scene there is: 1 the room */

extern void func_ov000_021aad74(void);
extern void func_ov000_021aad90(void);
extern void func_ov000_021aade4(void *unk0);    /* frees the path at 0x50 of it */
extern void func_ov000_021b0a58(void);          /* in the vertical blank */
extern void func_ov000_021b2334(void);          /* the same */

/* Of main: what the story does next */
extern int func_0201be58(void);                 /* not 0: the story goes on here */
extern int func_0201bf0c(void);                 /* the same; the difference is not known */
extern void func_0201c64c(void);                /* prepares its script */
extern int *func_02018b60(void);                /* and here it is */
extern int func_02018b14(void);                 /* not 0: another scene follows, like a duel */
extern void func_0201b7bc(void);
extern void func_0201c144(int value);
extern int func_02013980(void);                 /* the part of the day: 0 to 2 */
extern void func_020018b4(int fonts);           /* loads fonts, one bit for each */

/* 0x40 of these flags is not known. */
extern struct {
    char pad000[0x140];
    u32 flags;
} data_ov000_021c7304;

/* The main 3D engine */
#define REG_DISP3DCNT (*(volatile u16 *)0x04000060)
#define REG_SWAP_BUFFERS (*(volatile u32 *)0x04000540)
#define REG_VIEWPORT (*(volatile u32 *)0x04000580)

#endif /* GAME_OV000_CORE_H_ */
