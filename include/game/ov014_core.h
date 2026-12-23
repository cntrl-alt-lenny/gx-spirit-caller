/* game/ov014_core.h: overlay 14, where the player makes a character for a new game.
 *
 * It starts with the name keyboard of overlay 5. After that the lower screen shows the name, the
 * face and the hair with buttons to change them, and "OK"; the upper screen shows the character.
 * The name opens the keyboard again. After "Is this OK?" the name and the looks are saved.
 *
 * The files are in /CharaMake; the table of scenes in main (data_020c4204) calls the scene
 * "character creation". */
#ifndef GAME_OV014_CORE_H_
#define GAME_OV014_CORE_H_

#include "scene2d.h"

/* Texts of the game. */
enum {
    TEXT_YES = 0x1d,
    TEXT_NO = 0x1e,
    TEXT_NAME = 0x6a5,
    TEXT_FACE = 0x6a6,
    TEXT_HAIR = 0x6a7,
    TEXT_IS_THIS_OK = 0x6a8
};

/* The scene. Ov014_FinishCharaMake chooses if the keyboard follows. */
enum {
    STEP_INIT,
    STEP_UPDATE,
    STEP_FINISH,
    STEP_END,
    STEP_KEYBOARD,
    STEP_INIT_AGAIN                 /* the same function; STEP_UPDATE follows */
};
typedef struct {
    int step;
    int unk04;                      /* 0 at the start of each step */
    int gameText[15];               /* also gOv014_GameText */
    int nameFirst;                  /* 0x44: the scene has just started: only to the keyboard */
} CharaMakeScene;                   /* 0x48 bytes */
extern CharaMakeScene gOv014_Scene;
extern int gOv014_GameText[];
extern SceneStep gOv014_CharaMakeSteps[];

/* The font of the keyboard; loaded here once. */
#define FONT_MEMORY_SIZE 0x80000
extern char gOv014_FontMemory[];

/* One sprite set with one animation. */
typedef struct {
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation *sprite;
    void *files[2];                 /* the ncer and the nanr */
} SpriteSet;                        /* 0x14 bytes */

/* CharaMakeMenu.state, dialog and row. */
enum { MENU_FADE_IN, MENU_RUN, MENU_FADE_OUT };
enum { DIALOG_NONE, DIALOG_RUN, DIALOG_CLOSE };
enum { ROW_NAME, ROW_HAIR, ROW_FACE, ROW_OK };

typedef struct {
    int state;
    int dialog;                     /* what "Is this OK?" does */
    int timer;                      /* of the fade */
    char name[32];
    int toKeyboard;                 /* 0x2c: the keyboard follows, the menu comes back after it */
    int column, row;                /* the chosen button; column 0 goes back, 1 goes on */
    SpriteSet sprites;              /* 0x38 */
} CharaMakeMenu;                    /* 0x4c bytes */
extern CharaMakeMenu gOv014_Menu;

typedef struct {
    u16 x, y;
    u8 width, height;
    u16 priority, order;
    u16 target;                     /* row and column */
} MenuButton;                       /* 12 bytes */
#define TARGET(row, column) ((row) << 8 | (column))
enum {
    BUTTON_NAME, BUTTON_HAIR_BACK, BUTTON_HAIR_ON, BUTTON_FACE_BACK, BUTTON_FACE_ON, BUTTON_OK,
    BUTTONS
};
extern MenuButton gOv014_Buttons[BUTTONS];

/* The character. hair, face, clothes and disk are the numbers of files. */
#define HAIR_KINDS 10
#define FACE_KINDS 10
enum { PART_HAIR, PART_FACE, PART_CLOTHES, PART_DISK, PARTS };
enum { CHANGED_HAIR = 1, CHANGED_FACE = 2 };
typedef struct {
    int started;                    /* 0 as long as nothing has been chosen */
    SpriteSet parts[PARTS];
    u16 hair : 8;                   /* 0x54 */
    u16 face : 8;
    u16 clothes : 8;
    u16 disk : 8;
    int changed;                    /* 0x58: CHANGED_..., for one frame */
} CharaMakePlayer;                  /* 0x5c bytes */
extern CharaMakePlayer gOv014_Player;
/* nclr files of new hair and a new face, until the vertical blank. */
extern char *gOv014_PlayerPalettes[2];

/* Where the parts of the character are in the video memory for sprites. */
enum {
    FACE_PICTURE_OFFSET = 0x6000,
    CLOTHES_PICTURE_OFFSET = 0xa000,
    DISK_PICTURE_OFFSET = 0x12000
};
#define PATH_SIZE 0x40

/* "Is this OK?": it comes down over the lower screen; the text is on BG0, the frame on BG1. */
enum { DIALOG_COMING, DIALOG_OPEN, DIALOG_GOING };
enum { ANSWER_YES, ANSWER_NO };
#define DIALOG_STEPS 8
#define SCREEN_HEIGHT 192
typedef struct {
    int state;
    int touched;                    /* a button is under the touched point */
    int answer;
    int height;
    int buttonY;
    int step;
} YesNoDialog;                      /* 0x18 bytes */
extern YesNoDialog gOv014_Dialog;
#define IS_ON_YES(x, y, top, bottom) \
    ((x) >= 48 && (y) >= (top) && (x) < 96 && (y) < (bottom))
#define IS_ON_NO(x, y, top, bottom) \
    ((x) >= 160 && (y) >= (top) && (x) < 208 && (y) < (bottom))
#define DIALOG_BUTTON_HEIGHT 18

/* Paths: /CharaMake/... ("bottan" is the buttons, "wear" the clothes) and /Common/dialog_... */
extern char gOv014_PathBottanNcer[], gOv014_PathBottanNanr[], gOv014_PathBottanNcgr[],
    gOv014_PathBottanNclr[];
extern char gOv014_PathBg[];
extern char gOv014_PathDialogBase[], gOv014_PathDialogUnite[];
extern char gOv014_PathCursor01[], gOv014_PathCursor02[], gOv014_PathCursor03[];
extern char gOv014_PathHairNcer[], gOv014_PathHairNanr[], gOv014_PathHairNcgr[],
    gOv014_PathHairNclr[];
extern char gOv014_PathFaceNcer[], gOv014_PathFaceNanr[], gOv014_PathFaceNcgr[];
extern u8 gOv014_PathFaceNclr[12];  /* only the start; the rest follows it */
extern char gOv014_PathWearNcer[], gOv014_PathWearNanr[], gOv014_PathWearNcgr[],
    gOv014_PathWearNclr[];
extern char gOv014_PathDiskNcer[], gOv014_PathDiskNanr[], gOv014_PathDiskNcgr[],
    gOv014_PathDiskNclr[];

/* The steps, in order. */
extern int Ov014_InitCharaMake(void);
extern int Ov014_UpdateCharaMake(void);
extern int Ov014_FinishCharaMake(void);

/* The menu on the lower screen. */
extern int Ov014_InitMenu(CharaMakeMenu *menu);
extern int Ov014_FinishMenu(CharaMakeMenu *menu);
extern int Ov014_AddMenuSprites(CharaMakeMenu *menu);
extern int Ov014_UpdateMenu(CharaMakeMenu *menu);
extern int func_ov014_021b2fb8(CharaMakeMenu *menu);        /* draws the menu, loads its sprites */
extern int Ov014_IsButtonTouched(CharaMakeMenu *menu, MenuButton *button);
extern int Ov014_IsButtonReleased(CharaMakeMenu *menu, MenuButton *button);
extern int Ov014_ReadMenuInput(CharaMakeMenu *menu);
extern int Ov014_PressMenuButton(CharaMakeMenu *menu);
extern void Ov014_DrawChoice(CharaMakeMenu *menu, int which);
extern int Ov014_PulseColours(CharaMakeMenu *menu, u16 *dest, const u16 *colours, int count,
    int unk4);

/* The character on the upper screen. */
extern int Ov014_InitPlayer(CharaMakePlayer *player);
extern int Ov014_FreePlayerSprites(CharaMakePlayer *player);
extern int Ov014_AddPlayerSprites(CharaMakePlayer *player);
extern int Ov014_UpdatePlayer(CharaMakePlayer *player);
extern u32 Ov014_GetLooks(CharaMakePlayer *player);
extern void Ov014_LoadHair(CharaMakePlayer *player);
extern void Ov014_LoadFace(CharaMakePlayer *player);
extern void Ov014_SendPlayerPalettes(void);

/* The dialog. */
extern int Ov014_OpenDialog(YesNoDialog *dialog);
extern int Ov014_CloseDialog(YesNoDialog *dialog);
extern int Ov014_UpdateDialog(YesNoDialog *dialog);
extern int Ov014_AddDialogSprites(YesNoDialog *dialog);

/* The name keyboard of overlay 5. */
enum { KEYBOARD_NAME = 0, KEYBOARD_FIRST_NAME = 3 };
extern int func_ov005_021acfb0(void);                       /* runs it; 1 at the end */
extern int func_ov005_021ad018(char *text, int kind);       /* the text to change */
extern int func_ov005_021ad030(char *fontMemory, int size); /* where to load its font */
extern void func_0200197c(int fonts, char *memory, int size);   /* loads fonts to a given place */

#endif /* GAME_OV014_CORE_H_ */
