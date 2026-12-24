/* game/ov007_core.h: overlay 7, the viewer for attack effects.
 *
 * A tool of the developers: the table of scenes in main (data_020c4124) calls it "attack effect",
 * and its Japanese menu on the lower screen "effect view". The upper screen shows the card of a
 * monster in 3D, and the A button plays an attack on it. The player of scripts (script_player.h)
 * draws both; the menu chooses the kind of attack, its size and position, whether it is
 * reflected, and the monster. */
#ifndef GAME_OV007_CORE_H_
#define GAME_OV007_CORE_H_

#include "scene2d.h"
#include "script_player.h"

/* State of the menu and of the view. */
enum { VIEWER_START, VIEWER_RUN, VIEWER_DONE };

/* The menu. */
typedef struct {
    TextState text;
    int state;                      /* 0x34 */
    int timer;                      /* frames in this state */
    int attack;                     /* 0x3c: the chosen line of gOv007_Attacks */
    int size;                       /* small, middle, large */
    int position;                   /* left, middle, right */
    int isReflected;
    int monster;                    /* 0x4c: the line of data_020c95b4 */
} EffectMenu;                       /* 0x50 bytes */
extern EffectMenu gOv007_Menu;

/* The upper screen. */
typedef struct {
    Script *card;
    Script *effect;                 /* 0 when no attack runs */
    int state;
    int timer;
    int attack;                     /* 0x10: these belong to the attack that runs */
    int size;
    int unk18;
    int isReflected;
    int frame;                      /* 0x20 */
    char cardPath[0x20];            /* the picture of the monster */
} EffectView;                       /* 0x44 bytes */
extern EffectView gOv007_View;

/* The attacks. */
#define SIZES 3
#define POSITIONS 3
typedef struct {
    const u32 *script;
    const char *name;               /* "E1001" and so on, and the Japanese name */
    int sounds[SIZES];
    const short *soundFrames[SIZES];    /* when to play it; -1 ends the list */
} Attack;                           /* 0x20 bytes */
#define ATTACKS 19
extern const Attack gOv007_Attacks[ATTACKS];

/* A monster on a 3D card. The last line has the id -1. */
typedef struct {
    short id;                       /* of the card */
    short index;                    /* its own line */
    short unk4;
    short x, y, z;                  /* 0x06 */
    char pad0c[6];
    short unk12;
    char pad14[3];
    u8 unk17;
} CardMonster;                      /* 0x18 bytes */
extern CardMonster data_020c95b4[];

/* Values that all scripts can read: the first is a set of flags, and the third a position. */
enum { SHARED_FLAGS, SHARED_POSITION = 2 };
enum {
    FLAG_NEW_MONSTER = 0x2000,
    FLAG_NOT_REFLECTED = 0x4000,    /* set 10 frames after the start of the attack */
    FLAG_CLOSE = 0x8000             /* the viewer closes */
};

extern SceneState gOv007_SceneState;
extern SceneStep gOv007_EffectViewerSteps[];
extern int gOv007_GameText[15];
extern char gOv007_FontBuffer[];    /* 0x80000 bytes */

/* Texts of the menu, in Japanese. */
extern char gOv007_MenuFormat[];
extern char gOv007_TextSmall[], gOv007_TextMiddle[], gOv007_TextLarge[];
extern char gOv007_TextLeft[], gOv007_TextRight[];
extern char gOv007_TextNo[], gOv007_TextYes[];
extern char *gOv007_SizeTexts[SIZES], *gOv007_PositionTexts[POSITIONS], *gOv007_ReflectionTexts[2];
extern char gOv007_CardPathFormat[];    /* "/card128/%04d.5tx" */

/* The steps, in order. */
extern int Ov007_InitEffectViewer(void);
extern int Ov007_UpdateEffectViewer(void);
extern int Ov007_FinishEffectViewer(void);

/* The menu. */
extern void Ov007_ConstructMenu(EffectMenu *menu);
extern void Ov007_DestructMenu(EffectMenu *menu);
extern int Ov007_InitMenu(EffectMenu *menu);
extern int Ov007_EndMenu(EffectMenu *menu);
extern int Ov007_UpdateMenu(EffectMenu *menu);
extern int Ov007_DrawMenu(EffectMenu *menu);
extern int Ov007_StartMenu(EffectMenu *menu);
extern int Ov007_ReadMenuKeys(EffectMenu *menu);     /* 1 after B, which closes the viewer */
extern int Ov007_WriteMenuText(EffectMenu *menu);
extern int Ov007_SetUpMenuLayer(EffectMenu *menu);
extern int Ov007_ShowMenuLayer(EffectMenu *menu, int isShown);

/* The view. */
extern void Ov007_ConstructView(EffectView *view);
extern void Ov007_DestructView(EffectView *view);
extern int Ov007_InitView(EffectView *view);
extern int Ov007_EndView(EffectView *view);
extern int Ov007_UpdateView(EffectView *view);
extern int Ov007_DrawView(EffectView *view);
extern int Ov007_OpenMonsterScript(EffectView *view);
extern int Ov007_SetMonster(EffectView *view, int card);
extern int Ov007_SetPosition(EffectView *view, int position);
extern int Ov007_StartAttack(EffectView *view, int attack, int size, int position,
    int isReflected);
extern int Ov007_UpdateAttack(EffectView *view);
extern int Ov007_SetUpEffect(EffectView *view, Script *effect, int look);
extern int Ov007_IsSoundFrame(EffectView *view);
extern void Ov007_OnAttackEnd(Script **effect);
extern const char *Ov007_GetAttackName(EffectView *view, int attack);
extern int Ov007_GetAttackSound(EffectView *view, int attack, int size);
/* The line of a card, or 0. Some cards share the line of another one. */
extern CardMonster *Ov007_FindMonster(EffectView *view, int card);

extern int func_0202bc5c(int card);             /* the card whose line this one shares */
extern char *func_0202b0ac(int card);           /* its name */

/* The 3D engine of main; what the parameters mean is not known. */
extern void func_0200acf0(int models);          /* room for so many models */
extern void func_0200ad74(void);                /* frees it */
extern void func_0200dda8(void);                /* the animations of the models */
extern void func_0200e9a8(void);                /* draws the models */
extern int func_0200f838(u16 textureBanks, u16 paletteBanks, u32 size, u32 source, u32 arg);
extern int data_02103cc0, data_020c3d68;        /* the two bits for the end of a 3D frame */
extern void func_0200195c(int fonts, void *buffer, int size);   /* a font for that memory */

#endif /* GAME_OV007_CORE_H_ */
