/* The title screen: the animation, the menu, and the warning before a new game.
 *
 * Ov018_RunTitle does most of the work. It goes through the phases below, and in each it moves
 * layers and sprites by phaseTimer, which counts down in frames with 12 fraction bits. The main
 * engine has the upper screen. */
#include "game/card_files.h"
#include "game/ov018_core.h"
#include "game/sprite_paths.h"

extern char gOv018_PathStartObj01Ncgr[];
extern char gOv018_PathStartObj01Nclr[];
extern char gOv018_SpriteFile7[];
extern char gOv018_PathMenuNcer[];
extern char gOv018_PathWhirlNcgrJ[];
extern char gOv018_PathWhirlNclrJ[];
extern char gOv018_PathWhirlNanrJ[];
extern char gOv018_SpriteNcerFilesEntry4[];
extern char gOv018_PathWhirlNcgrE[];
extern char gOv018_PathWhirlNclrE[];
extern char gOv018_SpriteFile11[];
extern char gOv018_PathUzuENcer[];
extern char gOv018_PathStartObjGNcgr[];
extern char gOv018_PathStartObjGNclr[];
extern char gOv018_PathStartObjGNanr[];
extern char gOv018_PathStartObjGNcer[];
extern char gOv018_PathStartObjFNcgr[];
extern char gOv018_PathStartObjFNclr[];
extern char gOv018_PathStartObjFNanr[];
extern char gOv018_PathStartObjFNcer[];
extern char gOv018_PathStartObjINcgr[];
extern char gOv018_PathStartObjINclr[];
extern char gOv018_PathStartObjINanr[];
extern char gOv018_PathStartObjINcer[];
extern char gOv018_PathStartObjSNcgr[];
extern char gOv018_PathStartObjSNclr[];
extern char gOv018_PathStartObjSNanr[];
extern char gOv018_PathStartObjSNcer[];

/* The menu and whirl for each language. The last two words align the end of .data. */
struct {
    SpritePaths files[LANGUAGES][SPRITE_SETS];
    u32 padc0[2];
} gOv018_SpriteFiles = { {
    {
        { gOv018_PathStartObj01Ncgr, gOv018_PathStartObj01Nclr,
          gOv018_SpriteFile7, gOv018_PathMenuNcer },
        { gOv018_PathWhirlNcgrJ, gOv018_PathWhirlNclrJ,
          gOv018_PathWhirlNanrJ, gOv018_SpriteNcerFilesEntry4 },
    },
    {
        { gOv018_PathStartObj01Ncgr, gOv018_PathStartObj01Nclr,
          gOv018_SpriteFile7, gOv018_PathMenuNcer },
        { gOv018_PathWhirlNcgrE, gOv018_PathWhirlNclrE,
          gOv018_SpriteFile11, gOv018_PathUzuENcer },
    },
    {
        { gOv018_PathStartObjGNcgr, gOv018_PathStartObjGNclr,
          gOv018_PathStartObjGNanr, gOv018_PathStartObjGNcer },
        { gOv018_PathWhirlNcgrE, gOv018_PathWhirlNclrE,
          gOv018_SpriteFile11, gOv018_PathUzuENcer },
    },
    {
        { gOv018_PathStartObjFNcgr, gOv018_PathStartObjFNclr,
          gOv018_PathStartObjFNanr, gOv018_PathStartObjFNcer },
        { gOv018_PathWhirlNcgrE, gOv018_PathWhirlNclrE,
          gOv018_SpriteFile11, gOv018_PathUzuENcer },
    },
    {
        { gOv018_PathStartObjINcgr, gOv018_PathStartObjINclr,
          gOv018_PathStartObjINanr, gOv018_PathStartObjINcer },
        { gOv018_PathWhirlNcgrE, gOv018_PathWhirlNclrE,
          gOv018_SpriteFile11, gOv018_PathUzuENcer },
    },
    {
        { gOv018_PathStartObjSNcgr, gOv018_PathStartObjSNclr,
          gOv018_PathStartObjSNanr, gOv018_PathStartObjSNcer },
        { gOv018_PathWhirlNcgrE, gOv018_PathWhirlNclrE,
          gOv018_SpriteFile11, gOv018_PathUzuENcer },
    },
} };

/* Title.phase, in the order of the animation. The numbers are not in that order. */
enum {
    PHASE_START = 1,
    PHASE_WAIT,
    PHASE_LOGO_IN,
    PHASE_WHIRL = 5,
    PHASE_SUBTITLE_IN,
    PHASE_FLASH,
    PHASE_HOLD = 4,
    PHASE_LOGO_OUT = 8,
    PHASE_LOAD_TITLE,
    PHASE_SMALL_LOGO_IN,
    PHASE_TITLE_FLASH,
    PHASE_SKIP,                         /* the end of the animation, when it was skipped */
    PHASE_SHOW_MENU,
    PHASE_MENU,
    PHASE_CHOSEN,
    PHASE_WARNING_IN,
    PHASE_WARNING,
    PHASE_WARNING_OUT,
    PHASE_ERASE,
    PHASE_END
};

/* Title.choice */
enum { CHOICE_CONTINUE, CHOICE_NEW_GAME };

/* gSharedState.result; 0 when the music ended before a choice. */
enum { RESULT_NONE, RESULT_CONTINUE, RESULT_NEW_GAME };

/* The cells of the menu: a word as it is and as the current choice. */
enum { CELL_PLAIN, CELL_SELECTED };

/* Title.scroll: the layers of the main engine, then those of the sub engine. */
enum {
    SCROLL_BG0, SCROLL_BG1, SCROLL_BG2, SCROLL_BG3,
    SCROLL_DB_BG0, SCROLL_DB_BG1, SCROLL_DB_BG2, SCROLL_DB_BG3
};

#define SCREEN_WIDTH 256
#define SCREEN_CENTRE 128

/* The menu, in pixels. */
#define UPPER_WORD_Y 88
#define LOWER_WORD_Y 136
#define MENU_PALETTE 1              /* of "Continue"; "New Game" has palette 0 */

/* Texts of the game. */
enum { TEXT_INITIALISING = 0x2d, TEXT_ERASE_QUESTION = 0x322, TEXT_WARNING = 0x323 };

/* Sounds. An effect is 49 + the number of the archive of that name in sound_data.sdat. */
enum {
    MUSIC_OPENING = 0x30,               /* OP1, a stream */
    SOUND_CHAIN = 0x36,
    SOUND_NEW_GAME = 0x97,
    SOUND_TITLE1 = 0xc8,
    SOUND_TITLE2 = 0xc9,
    SOUND_TITLE3 = 0xca
};

typedef struct {
    int phase;
    int choice;
    int phaseLength, phaseTimer;        /* 0x008 */
    SpriteList screens[2];              /* 0x010: upper, lower */
    AnimationControl unusedControl;     /* 0x848: set up, but never used */
    void *animationFile, *cellFile;     /* 0x874 */
    AnimationBank *animationBank;
    CellBank *cellBank;
    CellAnimation whirl;                /* 0x884 */
    void *menuCells[2][2];                /* 0x8d8: [choice][CELL_] */
    CardFiles gameText;                   /* 0x8e8: the texts, first their language */
    int scroll[8][2];                   /* 0x924: x and y in pixels, sent by Ov018_VBlank */
    u16 menuColours[16];                /* 0x964 */
    int blinkTimer;                     /* 0x984: from the last change in the menu */
    void *bgFile;                       /* 0x988 */
    GraphicsLoadRequest bgLoad;              /* 0x98c */
    u16 onlyNewGame : 1;                /* 0x9b4: there is no saved game */
    u16 phaseDone : 1;
    u16 skip : 1;                       /* also: back from the warning */
    u16 bgWaiting : 1;                  /* bgLoad is for the next vertical blank */
} Title;

/* Defined here because the compiler reaches the later ones through the first, which it only does
 * for variables of the same file. Ov018_InitTitle clears Title in one call. */
Allocator gOv018_Allocator = {0};
int gOv018_PaletteProxy[5] = {0};
int gOv018_ImageProxy[9] = {0};
Title gOv018_Title = {0};

typedef struct {
    u32 : 8;
    u32 planes : 5;
    u32 : 19;
} DisplayControl;

typedef struct {
    short left, top, right, bottom;
} Rect;

extern void Touch_GetStartPoint(int *x, int *y);      /* where the touch began */
extern int Save_Exists(void);                 /* is there a saved game? */
extern int Save_DeleteAll(void);                 /* starts a new one and forgets the old */
extern int Save_Read(void);                 /* loads it */
extern int Sound_SetCaptureEffect(int effect);               /* a setting of the sound; not known */
extern int Sound_GetCurrentMusic(void);                 /* the music that is playing, or -1 */

static inline int getLanguage(void) {
    return gSave.language;
}

#define SCROLL_VALUE(layer) \
    ((gOv018_Title.scroll[layer][0] & 0x1ff) | ((gOv018_Title.scroll[layer][1] << 16) & 0x1ff0000))

/* Called at each vertical blank: scrolls the layers and loads a waiting background. */
void Ov018_VBlank(void) {
    Title *title = &gOv018_Title;

    REG_BG0OFS = SCROLL_VALUE(SCROLL_BG0);
    REG_BG1OFS = SCROLL_VALUE(SCROLL_BG1);
    REG_BG2OFS = SCROLL_VALUE(SCROLL_BG2);
    REG_BG3OFS = SCROLL_VALUE(SCROLL_BG3);
    REG_DB_BG0OFS = SCROLL_VALUE(SCROLL_DB_BG0);
    REG_DB_BG1OFS = SCROLL_VALUE(SCROLL_DB_BG1);
    REG_DB_BG2OFS = SCROLL_VALUE(SCROLL_DB_BG2);
    REG_DB_BG3OFS = SCROLL_VALUE(SCROLL_DB_BG3);
    if (gOv018_Title.bgWaiting == 1) {
        GraphicsLoad_Run(&title->bgLoad);
        Memory_Free(title->bgFile);
        title->bgFile = 0;
        title->bgWaiting = 0;
    }
}

/* Loads a background with 256 colours to a layer, now or at the next vertical blank. useSlot2:
 * extended palette slot 2 or 3 for BG0 and BG1. */
void Ov018_LoadBackground(int file, int layer, int useSlot2, int now) {
    Title *title = &gOv018_Title;
    GraphicsLoadRequest *load = &gOv018_Title.bgLoad;

    if (gOv018_Title.bgFile != 0) {
        Memory_Free(title->bgFile);
        title->bgFile = 0;
    }
    title->bgFile = File_Load(gOv018_BgFiles[gSharedState.version][file], 4, 0);
    GraphicsLoad_Init(load);
    load->layer = (u16)layer;
    switch (layer) {
    case LAYER_BG0:
    case LAYER_DB_BG0:
        load->extendedSlot = useSlot2 == 0 ? 0 : 2;
        break;
    case LAYER_BG1:
    case LAYER_DB_BG1:
        load->extendedSlot = useSlot2 == 0 ? 1 : 3;
        break;
    case LAYER_BG2:
    case LAYER_DB_BG2:
        load->extendedSlot = 2;
        break;
    case LAYER_BG3:
    case LAYER_DB_BG3:
        load->extendedSlot = 3;
        break;
    }
    load->file = title->bgFile;
    load->useExtendedPalette = 1;
    if (now == 1 && title->bgFile != 0) {
        GraphicsLoad_Run(load);
        Memory_Free(title->bgFile);
        title->bgFile = 0;
        title->bgWaiting = 0;
    } else {
        title->bgWaiting = 1;
    }
}

/* Loads a background with ordinary palettes of 16 colours to a layer, now. */
void Ov018_LoadBackground16(int file, int layer, int unused) {
    GraphicsLoadRequest load;
    void *data = File_Load(gOv018_BgFiles[gSharedState.version][file], 4, 0);

    GraphicsLoad_Init(&load);
    load.layer = (u16)layer;
    load.file = data;
    load.useExtendedPalette = 0;
    GraphicsLoad_Run(&load);
    Memory_Free(data);
}

/* The language of a sprite set. The whirl only differs between Japanese and the rest, so the
 * version of the game chooses it: 0 is Japanese in both. */
int Ov018_GetSpriteLanguage(int set) {
    if (set != SPRITES_WHIRL) {
        return getLanguage();
    }
    switch (gSharedState.version) {
    case VERSION_JAPANESE:
        return 0;
    case VERSION_AMERICAN:
        return 1;
    case VERSION_EUROPEAN:
        return 2;
    }
    return 0;
}

/* Loads the picture and the colours of a sprite set into the memory of a screen. */
void Ov018_LoadSpriteGraphics(int set, int vram, int pictureOffset, int coloursOffset) {
    void *picture;
    void *colours;
    int language = Ov018_GetSpriteLanguage(set);
    void *pictureFile;
    void *coloursFile;

    pictureFile = SpriteFile_LoadPicture(&picture,
        gOv018_SpriteFiles.files[language][set].ncgr);
    NNS_G2dLoadImage1DMapping(picture, pictureOffset, vram, gOv018_ImageProxy);
    Memory_Free(pictureFile);
    coloursFile = SpriteFile_LoadPalette(&colours,
        gOv018_SpriteFiles.files[language][set].nclr);
    NNS_G2dLoadPalette(colours, coloursOffset, vram, gOv018_PaletteProxy);
    Memory_Free(coloursFile);
}

/* Loads the animations and the cells of a sprite set. The files have to stay in memory. */
void Ov018_LoadSpriteBanks(int set, void **animationFile, void **cellFile,
    AnimationBank **animationBank, CellBank **cellBank) {
    int language = Ov018_GetSpriteLanguage(set);

    *animationFile = SpriteFile_LoadAnimations(animationBank,
        gOv018_SpriteFiles.files[language][set].nanr);
    *cellFile = SpriteFile_LoadCells(cellBank,
        gOv018_SpriteFiles.files[language][set].ncer);
}

void Ov018_FreeSpriteBanks(void **animationFile, void **cellFile) {
    if (*animationFile != 0) {
        Memory_Free(*animationFile);
        *animationFile = 0;
    }
    if (*cellFile != 0) {
        Memory_Free(*cellFile);
        *cellFile = 0;
    }
}

/* The colours of the current choice: darker and back, once in 60 frames. */
void Ov018_PulseColours(u16 *dest) {
    Title *title = &gOv018_Title;
    int phase = (gOv018_Title.blinkTimer >> 12) % 60;
    int amount;

    if (phase < 30) {
        amount = phase * 255 / 30;
    } else {
        amount = (60 - phase) * 255 / 30;
    }
    Ov018_DarkenColours(&title->menuColours[1], dest, ((u16)amount << 16) | 11);
}

/* The colours of the choice that was made: bright for two frames, normal for two frames. */
void Ov018_BlinkColours(u16 *dest) {
    Title *title = &gOv018_Title;
    u16 amount = ((gOv018_Title.blinkTimer >> 12) & 2) ? 0xff : 0;

    Ov018_BrightenColours(&title->menuColours[1], dest, (amount << 16) | 12);
}

/* Appends the sprites of one cell to a list and returns their number. */
int Ov018_AddCellSprites(SpriteManager *manager, Sprite **out, const void *cell, int x, int y) {
    int position[2];
    int free = NNS_G2dGetOamManagerOamCapacity(manager);
    int count;

    position[0] = FX(x);
    position[1] = FX(y);
    count = NNS_G2dMakeCellToOams(*out, (u16)free, cell, 0, position, 0, 0);
    *out += count;
    return count;
}

/* The words "New Game": the lower choice, or the only one, in the place of the upper. */
int Ov018_AddNewGameSprites(SpriteManager *manager, Sprite **out) {
    Title *title = &gOv018_Title;
    int cell;
    int y;
    int count;

    if (!gOv018_Title.onlyNewGame) {
        y = LOWER_WORD_Y;
        cell = (title->choice == CHOICE_NEW_GAME) ? CELL_SELECTED : CELL_PLAIN;
    } else {
        y = UPPER_WORD_Y;
        cell = CELL_SELECTED;
    }
    count = Ov018_AddCellSprites(manager, out, title->menuCells[CHOICE_NEW_GAME][cell],
        SCREEN_CENTRE, y);
    if (cell == CELL_SELECTED) {
        switch (title->phase) {
        case PHASE_SKIP:
        case PHASE_MENU:
            Ov018_PulseColours(DB_OBJ_PALETTE(0) + 1);
            break;
        case PHASE_CHOSEN:
            Ov018_BlinkColours(DB_OBJ_PALETTE(0) + 1);
            break;
        }
    } else {
        MIi_CpuCopy16(title->menuColours, DB_OBJ_PALETTE(0), PALETTE_SIZE);
    }
    if (title->phase == PHASE_SKIP) {
        MIi_CpuCopy16(title->menuColours, DB_OBJ_PALETTE(MENU_PALETTE), PALETTE_SIZE);
    }
    return count;
}

/* The word "Continue", unless there is nothing to continue. */
int Ov018_AddContinueSprites(SpriteManager *manager, Sprite **out) {
    Title *title = &gOv018_Title;
    Sprite *sprite = *out;
    int cell;
    int count = 0;
    int i;

    if (!gOv018_Title.onlyNewGame) {
        cell = (title->choice == CHOICE_CONTINUE) ? CELL_SELECTED : CELL_PLAIN;
        count = Ov018_AddCellSprites(manager, out, title->menuCells[CHOICE_CONTINUE][cell],
            SCREEN_CENTRE, UPPER_WORD_Y);
        for (i = 0; i < count; i++) {
            sprite->attr01 &= ~ATTR01_MODE_MASK;
            sprite->attr2 = (sprite->attr2 & ~ATTR2_PALETTE_MASK) | ATTR2_PALETTE(MENU_PALETTE);
            sprite++;
        }
        if (cell == CELL_SELECTED) {
            switch (title->phase) {
            case PHASE_MENU:
                Ov018_PulseColours(DB_OBJ_PALETTE(MENU_PALETTE) + 1);
                break;
            case PHASE_CHOSEN:
                Ov018_BlinkColours(DB_OBJ_PALETTE(MENU_PALETTE) + 1);
                break;
            }
        } else {
            MIi_CpuCopy16(title->menuColours, DB_OBJ_PALETTE(MENU_PALETTE), PALETTE_SIZE);
        }
        if (title->phase == PHASE_SKIP) {
            MIi_CpuCopy16(title->menuColours, DB_OBJ_PALETTE(MENU_PALETTE), PALETTE_SIZE);
        }
    }
    return count;
}

/* The whirl behind the large subtitle, x pixels from its place; also plays it. */
int Ov018_AddWhirlSprites(SpriteManager *manager, Sprite **out, int x) {
    int position[2];
    int free = NNS_G2dGetOamManagerOamCapacity(manager);
    int count;

    NNS_G2dTickCellAnimation(&gOv018_Title.whirl, ONE_FRAME);
    position[0] = FX(x + SCREEN_CENTRE);
    position[1] = FX(96);
    count = NNS_G2dMakeCellToOams(*out, (u16)free, gOv018_Title.whirl.currentCell, 0,
            position, 0, 0);
    *out += count;
    return count;
}

void Ov018_CheckSkipTouch(void) {
    Title *title = &gOv018_Title;

    if (Touch_IsPressed() == 0) {
        return;
    }
    title->skip = 1;
}

void Ov018_CheckSkipKeys(void) {
    u16 pressed = gKeys.pressed;
    Title *title = &gOv018_Title;

    if (pressed & KEY_A) {
        title->skip = 1;
        return;
    }
    if (pressed & KEY_B) {
        title->skip = 1;
    }
}

/* A rectangle in the middle of the screen. */
static inline void setRect(Rect *rect, int width, int top, int height) {
    rect->left = SCREEN_CENTRE - (width >> 1);
    rect->top = top;
    rect->right = rect->left + width;
    rect->bottom = rect->top + height;
}

/* A touch chooses a word, and a touch of the current choice takes it. */
void Ov018_ReadMenuTouch(void) {
    Rect words[2];
    int x, y;
    Title *title = &gOv018_Title;
    Rect *word;
    int i;

    if (!Touch_IsPressed()) {
        return;
    }
    Touch_GetStartPoint(&x, &y);
    if (!title->onlyNewGame) {
        word = &words[CHOICE_CONTINUE];
        if (title->choice == CHOICE_CONTINUE) {
            setRect(word, gOv018_SelectedContinueWidths[getLanguage()], 78, 20);
        } else {
            setRect(word, gOv018_ContinueWidths[getLanguage()], 80, 17);
        }
        word = &words[CHOICE_NEW_GAME];
        if (title->choice == CHOICE_NEW_GAME) {
            setRect(word, gOv018_SelectedNewGameWidths[getLanguage()], 126, 20);
        } else {
            setRect(word, gOv018_NewGameWidths[getLanguage()], 128, 17);
        }
    } else {
        int width = gOv018_SelectedNewGameWidths[getLanguage()];
        word = &words[CHOICE_NEW_GAME];
        setRect(word, width, 78, 20);
        title->choice = CHOICE_NEW_GAME;
        words[CHOICE_CONTINUE].left = -1;
        words[CHOICE_CONTINUE].top = -1;
        words[CHOICE_CONTINUE].right = -1;
        words[CHOICE_CONTINUE].bottom = -1;
    }

    for (i = 0, word = words; i < 2; i++, word++) {
        if (x >= word->left && x <= word->right && y >= word->top && y <= word->bottom) {
            if (title->choice == i) {
                Sound_PlayEffect(SOUND_NEW_GAME, -1, 0, 1);
                title->phaseDone = 1;
                title->blinkTimer = 0;
                return;
            } else {
                Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                title->choice = i;
                title->blinkTimer = 0;
                return;
            }
        }
    }
}

void Ov018_ReadMenuKeys(void) {
    Title *title = &gOv018_Title;
    u16 pressed;
    u16 repeated;

    pressed = gKeys.pressed;
    if (pressed & KEY_A) {
        Sound_PlayEffect(SOUND_NEW_GAME, -1, 0, 1);
        title->phaseDone = 1;
        title->blinkTimer = 0;
        return;
    }
    if (title->onlyNewGame) {
        return;
    }
    repeated = gKeys.repeated;
    if ((repeated & KEY_UP) && title->choice > CHOICE_CONTINUE) {
        Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
        title->choice = title->choice - 1;
        title->blinkTimer = 0;
        return;
    }
    if (!(repeated & KEY_DOWN)) {
        return;
    }
    if (title->choice >= CHOICE_NEW_GAME) {
        return;
    }
    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
    title->choice = title->choice + 1;
    title->blinkTimer = 0;
}

/* Start erases the saved game, B goes back to the menu. */
void Ov018_ReadWarningKeys(void) {
    Title *title = &gOv018_Title;
    u16 pressed;

    pressed = gKeys.pressed;
    if (pressed & KEY_START) {
        Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1);
        title->phaseDone = 1;
        title->blinkTimer = 0;
        return;
    }
    if (!(pressed & KEY_B)) {
        return;
    }
    Sound_PlayEffect(SOUND_RETURN, -1, 0, 1);
    title->skip = 1;
    title->blinkTimer = 0;
}

/* First step: clears everything and sets up the screens. */
int Ov018_InitTitle(void) {
    volatile u32 *display = &REG_DISPCNT;
    Title *title = &gOv018_Title;

    display[0] &= ~PLANES_MASK;
    display[0x400] &= ~PLANES_MASK;             /* of the sub engine */
    Fill32(0, title, sizeof(Title));
    NNS_FndInitAllocatorForExpHeap(&gOv018_Allocator, gMemoryState.heap, 4);
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    NNS_G2dInitAnimCtrl(&gOv018_Title.unusedControl);
    CardData_SetWork(&gOv018_Title.gameText);
    gOv018_Title.gameText.language = getLanguage();
    Text_LoadHalfWidthFonts(12);
    NNS_G2dInitImageProxy(gOv018_ImageProxy);
    NNS_G2dInitImagePaletteProxy(gOv018_PaletteProxy);
    REG_POWCNT1 |= LCD_SWAP;

    /* The main engine: the upper screen. */
    MIi_CpuClearFast(ATTR0_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForBG(VRAM_A);
    REG_DISPCNT &= ~0x07000000;
    REG_DISPCNT &= ~0x38000000;
    GX_SetBankForBGExtPltt(VRAM_F | VRAM_G);
    GX_SetGraphicsMode(1, 0, 0);
    REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP)
        | (BG_WIDTH_512 | BG_256_COLOURS | BG_MAP(28) | BG_TILES(0));
    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP)
        | (BG_WIDTH_512 | BG_256_COLOURS | BG_MAP(30) | BG_TILES(2));
    REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | (BG_256_COLOURS | BG_MAP(27) | BG_TILES(4));

    /* The sub engine: the lower screen. */
    MIi_CpuClearFast(ATTR0_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP)
        | (BG_WIDTH_512 | BG_SLOT_PLUS_2 | BG_256_COLOURS | BG_MAP(28) | BG_TILES(4));
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | (BG_SLOT_PLUS_2 | BG_MAP(30) | BG_TILES(4));
    REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_256_COLOURS | BG_MAP(31) | BG_TILES(0));
    SpriteList_Create(2);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    NNS_G2dInitOamManagerModule();
    G2d_ReserveSpriteSlots(&gOv018_Title.screens[1].manager, 0, 128, 1);

    if (Save_Exists() == 0) {
        title->onlyNewGame = 1;
        title->choice = CHOICE_NEW_GAME;
    } else {
        title->onlyNewGame = 0;
        title->choice = CHOICE_CONTINUE;
    }
    gSharedState.result = RESULT_NONE;
    VBlank_SetCallback(Ov018_VBlank);
    title->phase = 0;
    return 1;
}

static inline void startTimer(int frames) {
    gOv018_Title.phaseLength = frames;
    gOv018_Title.phaseTimer = frames;
}

/* Second step: loads the sky and the island and makes both screens black. */
int Ov018_LoadTitleBackgrounds(void) {
    startTimer(FRAMES(30));
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    Ov018_LoadBackground(BG_SKY, LAYER_BG3, 1, 1);
    Ov018_LoadBackground(BG_ISLAND, LAYER_DB_BG3, 1, 1);
    return 1;
}

static inline void setPriority(volatile u16 *reg, int priority) {
    *reg = (*reg & ~BGCNT_PRIORITY) | priority;
}

/* Third step: from black to the sky and the island, with the music. */
int Ov018_FadeInTitle(void) {
    Title *title = &gOv018_Title;
    int brightness;
    int timer;

    if (gOv018_Title.phaseTimer == gOv018_Title.phaseLength) {
        if (Sound_GetCurrentMusic() == -1) {
            Sound_SetCaptureEffect(0);
            Sound_PlayMusic(MUSIC_OPENING, 1, 0, -1);
        }
        ((DisplayControl *)0x04000000)->planes = PLANE_BG3;
        ((DisplayControl *)0x04001000)->planes = PLANE_BG3;
        setPriority(&REG_BG0CNT, 0);
        setPriority(&REG_BG1CNT, 1);
        setPriority(&REG_BG2CNT, 2);
        setPriority(&REG_BG3CNT, 3);
        setPriority(&REG_DB_BG0CNT, 0);
        setPriority(&REG_DB_BG1CNT, 1);
        setPriority(&REG_DB_BG2CNT, 2);
        setPriority(&REG_DB_BG3CNT, 3);
        GX_DispOn();
        *(u32 *)0x04001000 |= DISPLAY_ON;
    }

    timer = title->phaseTimer - ONE_FRAME;
    title->phaseTimer = timer;
    if (timer < 0) {
        title->phaseTimer = 0;
    }
    brightness = -(title->phaseTimer << 4) / title->phaseLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (title->phaseTimer != 0) {
        return 0;
    }
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    startTimer(FRAMES(60));
    title->phase = PHASE_START;
    return 1;
}

#define SET_PLANES(display, planes) ((display) = ((display) & ~PLANES_MASK) | PLANES(planes))
#define GET_PLANES(display) (((display) & PLANES_MASK) >> 8)

static inline void showPlanes(volatile u32 *display, int planes) {
    u32 shown = GET_PLANES(*display);

    SET_PLANES(*display, shown | planes);
}

/* How far the phase still has to go, from length down to 0. */
#define REMAINING(length) ((title->phaseTimer * (length)) / title->phaseLength)

/* Fourth step, and nearly all of the scene. Every frame: starts the sprite lists, does one frame
 * of the phase, sends the sprites, reads the touch screen or else the keys, and goes on to the
 * next phase. */
int Ov018_RunTitle(void) {
    Title *title = &gOv018_Title;
    int finished = 0;
    int i;
    SpriteList *screen = gOv018_Title.screens;
    Sprite *sprites[2];
    int counts[2] = {0, 0};
    int x, y;
    /* text is a string, and in one place a tile number: with a variable for each the function
     * does not match. */
    int n, map, text;
    u16 *mapEntry;

    gOv018_Title.blinkTimer += ONE_FRAME;
    for (i = 0; i < 2; screen++, i++) {
        NNS_G2dApplyOamManagerToHW(&screen->manager);
        NNS_G2dResetOamManagerBuffer(&screen->manager);
    }
    sprites[0] = title->screens[0].sprites;
    sprites[1] = title->screens[1].sprites;

    switch (title->phase) {
    case PHASE_START:
        REG_BLDCNT = 0;
        REG_DB_BLDCNT = 0;
        Ov018_LoadBackground(BG_LOGO, LAYER_BG0, 0, 0);
        title->scroll[SCROLL_BG0][0] = SCREEN_WIDTH;
        title->scroll[SCROLL_BG0][1] = 0;
        title->phaseDone = 1;
        break;

    case PHASE_WAIT:
        title->phaseTimer -= ONE_FRAME;
        if (title->phaseTimer <= 0) {
            title->phaseDone = 1;
        }
        break;

    case PHASE_LOGO_IN:
        if (title->phaseTimer == title->phaseLength) {
            showPlanes(&REG_DISPCNT, PLANE_BG0);
        }
        title->phaseTimer -= ONE_FRAME;
        title->scroll[SCROLL_BG0][0] = REMAINING(SCREEN_WIDTH);
        title->scroll[SCROLL_BG0][1] = 0;
        if (title->phaseTimer <= 0) {
            Ov018_LoadSpriteGraphics(SPRITES_WHIRL, VRAM_2D_SUB, 0, 0);
            Ov018_LoadSpriteBanks(SPRITES_WHIRL, &title->animationFile, &title->cellFile,
                &title->animationBank, &title->cellBank);
            NNS_G2dInitCellAnimation(&title->whirl,
                NNS_G2dGetAnimSequenceByIdx(title->animationBank, 0), title->cellBank);
            NNS_G2dSetCellAnimationSpeed(&title->whirl, ONE_FRAME);
            title->whirl.control.active = 1;
            title->phaseDone = 1;
        }
        break;

    case PHASE_WHIRL:
        if (title->phaseTimer == title->phaseLength) {
            Sound_PlayEffect(SOUND_TITLE1, -1, 0, 1);
            showPlanes(&REG_DB_DISPCNT, PLANE_OBJ);
        }
        counts[1] += Ov018_AddWhirlSprites(&title->screens[1].manager, &sprites[1], 0);
        title->phaseTimer -= ONE_FRAME;
        if (title->phaseTimer <= 0) {
            Ov018_LoadBackground(BG_SUBTITLE, LAYER_DB_BG0, 1, 0);
            title->scroll[SCROLL_DB_BG0][0] = SCREEN_WIDTH;
            title->scroll[SCROLL_DB_BG0][1] = 0;
            title->phaseDone = 1;
        }
        break;

    case PHASE_SUBTITLE_IN:
        if (title->phaseTimer == title->phaseLength) {
            showPlanes(&REG_DB_DISPCNT, PLANE_BG0);
        }
        title->phaseTimer -= ONE_FRAME;
        title->scroll[SCROLL_DB_BG0][0] = 2 * SCREEN_WIDTH - REMAINING(SCREEN_WIDTH);
        title->scroll[SCROLL_DB_BG0][1] = 0;
        counts[1] += Ov018_AddWhirlSprites(&title->screens[1].manager, &sprites[1], 0);
        if (title->phaseTimer <= 0) {
            title->phaseDone = 1;
        }
        break;

    case PHASE_FLASH:
        if (title->phaseTimer == title->phaseLength) {
            Sound_PlayEffect(SOUND_TITLE2, -1, 0, 1);
        }
        title->phaseTimer -= ONE_FRAME;
        n = REMAINING(16);
        G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG0, n);
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, n);
        counts[1] += Ov018_AddWhirlSprites(&title->screens[1].manager, &sprites[1], 0);
        if (title->phaseTimer <= 0) {
            G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG0, 0);
            G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, 0);
            title->phaseDone = 1;
        }
        break;

    case PHASE_HOLD:
        title->phaseTimer -= ONE_FRAME;
        counts[1] += Ov018_AddWhirlSprites(&title->screens[1].manager, &sprites[1], 0);
        if (title->phaseTimer <= 0) {
            title->phaseDone = 1;
        }
        break;

    case PHASE_LOGO_OUT:
        title->phaseTimer -= ONE_FRAME;
        title->scroll[SCROLL_BG0][0] = REMAINING(SCREEN_WIDTH) - SCREEN_WIDTH;
        title->scroll[SCROLL_BG0][1] = 0;
        n = SCREEN_WIDTH - REMAINING(SCREEN_WIDTH);
        title->scroll[SCROLL_DB_BG0][0] = n;
        title->scroll[SCROLL_DB_BG0][1] = 0;
        counts[1] += Ov018_AddWhirlSprites(&title->screens[1].manager, &sprites[1], -n);
        if (title->phaseTimer <= 0) {
            {
                /* A mistake of the original: it reads the planes of the wrong engine. */
                u32 shown = GET_PLANES(REG_DB_DISPCNT);
                SET_PLANES(REG_DISPCNT, shown & ~PLANE_BG0);
            }
            {
                u32 shown = GET_PLANES(REG_DB_DISPCNT);
                SET_PLANES(REG_DB_DISPCNT, shown & ~(PLANE_BG0 | PLANE_OBJ));
            }
            title->phaseDone = 1;
        }
        break;

    case PHASE_LOAD_TITLE:
        /* One file in each of the last frames. */
        title->phaseTimer -= ONE_FRAME;
        switch (title->phaseTimer >> 12) {
        case 5:
            Ov018_LoadBackground(BG_SMALL_LOGO, LAYER_BG0, 0, 0);
            title->scroll[SCROLL_BG0][0] = SCREEN_WIDTH;
            title->scroll[SCROLL_BG0][1] = 0;
            break;
        case 4:
            Ov018_LoadBackground(BG_SMALL_SUBTITLE, LAYER_BG1, 0, 0);
            title->scroll[SCROLL_BG1][0] = SCREEN_WIDTH;
            title->scroll[SCROLL_BG1][1] = 0;
            break;
        case 3:
            Ov018_LoadBackground16(BG_COPYRIGHT, LAYER_DB_BG1, 0);
            title->scroll[SCROLL_DB_BG1][0] = 0;
            title->scroll[SCROLL_DB_BG1][1] = 0;
            break;
        case 2:
            NNS_G2dInitImageProxy(gOv018_ImageProxy);
            NNS_G2dInitImagePaletteProxy(gOv018_PaletteProxy);
            Ov018_LoadSpriteGraphics(SPRITES_MENU, VRAM_2D_SUB, 0, 0);
            MIi_CpuCopy16(DB_OBJ_PALETTE(0), DB_OBJ_PALETTE(MENU_PALETTE), PALETTE_SIZE);
            MIi_CpuCopy16(DB_OBJ_PALETTE(0), title->menuColours, PALETTE_SIZE);
            /* fall through */
        case 1:
            Ov018_FreeSpriteBanks(&title->animationFile, &title->cellFile);
            Ov018_LoadSpriteBanks(SPRITES_MENU, &title->animationFile, &title->cellFile,
                &title->animationBank, &title->cellBank);
            for (i = 0; i < 4; i++) {
                title->menuCells[i / 2][i % 2] =
                    NNS_G2dGetCellDataByIdx(title->cellBank, (u16)i);
            }
            break;
        }
        if (title->phaseTimer <= 0) {
            title->phaseDone = 1;
        }
        break;

    case PHASE_SMALL_LOGO_IN:
        if (title->phaseTimer == title->phaseLength) {
            showPlanes(&REG_DISPCNT, PLANE_BG0 | PLANE_BG1);
        }
        title->phaseTimer -= ONE_FRAME;
        title->scroll[SCROLL_BG0][0] = REMAINING(SCREEN_WIDTH);
        title->scroll[SCROLL_BG0][1] = 0;
        title->scroll[SCROLL_BG1][0] = 2 * SCREEN_WIDTH - REMAINING(SCREEN_WIDTH);
        title->scroll[SCROLL_BG1][1] = 0;
        if (title->phaseTimer <= 0) {
            title->phaseDone = 1;
        }
        break;

    case PHASE_TITLE_FLASH:
        G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG0 | PLANE_BG1, REMAINING(16));
        if (title->phaseTimer == title->phaseLength) {
            Sound_PlayEffect(SOUND_TITLE3, -1, 0, 1);
            Ov018_LoadBackground(BG_TITLE, LAYER_BG0, 0, 0);
            title->scroll[SCROLL_BG0][0] = 0;
            title->scroll[SCROLL_BG0][1] = 0;
        }
        title->phaseTimer -= ONE_FRAME;
        if (title->phaseTimer <= 0) {
            G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG0, 0);
            G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, 0);
            title->phaseDone = 1;
        }
        break;

    case PHASE_SKIP:
        n = REMAINING(16);
        G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG3, n);
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_BG1 | PLANE_BG3 | PLANE_OBJ, n);
        if (title->phaseTimer == title->phaseLength) {
            Ov018_LoadBackground16(BG_COPYRIGHT, LAYER_DB_BG1, 0);
            Ov018_LoadBackground(BG_TITLE, LAYER_BG0, 0, 0);
            title->scroll[SCROLL_BG0][0] = 0;
            title->scroll[SCROLL_BG0][1] = 0;
            title->scroll[SCROLL_DB_BG0][0] = 0;
            title->scroll[SCROLL_DB_BG0][1] = 0;
            title->scroll[SCROLL_DB_BG1][0] = 0;
            title->scroll[SCROLL_DB_BG1][1] = 0;
            NNS_G2dInitImageProxy(gOv018_ImageProxy);
            NNS_G2dInitImagePaletteProxy(gOv018_PaletteProxy);
            Ov018_LoadSpriteGraphics(SPRITES_MENU, VRAM_2D_SUB, 0, 0);
            MIi_CpuCopy16(DB_OBJ_PALETTE(0), DB_OBJ_PALETTE(MENU_PALETTE), PALETTE_SIZE);
            MIi_CpuCopy16(DB_OBJ_PALETTE(0), title->menuColours, PALETTE_SIZE);
            Ov018_FreeSpriteBanks(&title->animationFile, &title->cellFile);
            Ov018_LoadSpriteBanks(SPRITES_MENU, &title->animationFile, &title->cellFile,
                &title->animationBank, &title->cellBank);
            for (i = 0; i < 4; i++) {
                title->menuCells[i / 2][i % 2] =
                    NNS_G2dGetCellDataByIdx(title->cellBank, (u16)i);
            }
            SET_PLANES(REG_DISPCNT, PLANE_BG0 | PLANE_BG3);
            SET_PLANES(REG_DB_DISPCNT, PLANE_BG1 | PLANE_BG3 | PLANE_OBJ);
        }
        title->phaseTimer -= ONE_FRAME;
        counts[1] += Ov018_AddNewGameSprites(&title->screens[1].manager, &sprites[1]);
        counts[1] += Ov018_AddContinueSprites(&title->screens[1].manager, &sprites[1]);
        if (title->phaseTimer <= 0) {
            G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG0 | PLANE_BG3, 0);
            G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_BG1 | PLANE_OBJ, 0);
            title->phaseDone = 1;
        }
        break;

    case PHASE_SHOW_MENU:
        title->phaseTimer -= ONE_FRAME;
        SET_PLANES(REG_DISPCNT, PLANE_BG0 | PLANE_BG3);
        if (title->phaseTimer <= 0) {
            G2x_SetPlaneBrightness(&REG_BLDCNT, 0, 0);
            G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0, 0);
            showPlanes(&REG_DB_DISPCNT, PLANE_BG1 | PLANE_OBJ);
            title->phaseTimer = 0;
            title->phaseLength = 0;
            title->phaseDone = 1;
        }
        break;

    case PHASE_MENU:
        counts[1] += Ov018_AddNewGameSprites(&title->screens[1].manager, &sprites[1]);
        counts[1] += Ov018_AddContinueSprites(&title->screens[1].manager, &sprites[1]);
        break;

    case PHASE_CHOSEN:
        counts[1] += Ov018_AddNewGameSprites(&title->screens[1].manager, &sprites[1]);
        counts[1] += Ov018_AddContinueSprites(&title->screens[1].manager, &sprites[1]);
        title->phaseTimer -= ONE_FRAME;
        if (title->phaseTimer <= 0) {
            title->phaseTimer = 0;
            title->phaseLength = 0;
            title->phaseDone = 1;
        }
        break;

    case PHASE_WARNING_IN:
        /* First the title and the menu disappear, then the background goes half dark. */
        title->phaseTimer -= ONE_FRAME;
        if (title->phaseTimer >= (title->phaseLength >> 1)) {
            n = ((title->phaseLength - title->phaseTimer) << 4) / (title->phaseLength >> 1);
            counts[1] += Ov018_AddNewGameSprites(&title->screens[1].manager, &sprites[1]);
            counts[1] += Ov018_AddContinueSprites(&title->screens[1].manager, &sprites[1]);
            G2x_SetBlendAlpha_(&REG_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3, 16 - n, n);
            G2x_SetBlendAlpha_(&REG_DB_BLDCNT, PLANE_BG0 | PLANE_OBJ, PLANE_BG3, 16 - n, n);
        } else {
            n = (title->phaseTimer << 3) / (title->phaseLength >> 1) - 8;
            SET_PLANES(REG_DISPCNT, PLANE_BG3);
            SET_PLANES(REG_DB_DISPCNT, PLANE_BG3);
            G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG3, n);
            G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG3, n);
        }
        if (title->phaseTimer <= 0) {
            /* The text, on BG0 of the upper screen: 30 by 24 tiles, from tile 1. The heading is
             * drawn with palette 15 and the question with palette 14. */
            n = (int)G2_GetBG0CharPtr();
            map = (int)G2_GetBG0ScrPtr();
            Fill32(0, (void *)n, 0x8000);
            REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | BG_MAP(28);
            Text_InitArea(&gTextState, 30, 24);
            Text_SetLanguage(getLanguage());
            Text_SetColours(15, 1);
            text = (int)GameText_Get(TEXT_WARNING);
            Text_DrawWithOutline(&gTextState, (char *)text, (char *)n + TILE_SIZE,
                (240 - Text_GetWidth((char *)text, 14)) >> 1, 4, 14);
            Text_SetColours(14, 1);
            text = (int)GameText_Get(TEXT_ERASE_QUESTION);
            Text_Draw(&gTextState, (char *)text, (char *)n + TILE_SIZE, 1, 33, 12);
            Text_GetEndPoint(&gTextState, &x, &y);
            n = ((192 - y) >> 1) / 8;           /* empty rows above, to centre the text */
            Fill32(0, (void *)map, n << 6);
            mapEntry = (u16 *)map + n * 32;
            text = 1;
            for (y = n; y < n + 4; y++) {
                *mapEntry++ = 0xf000;
                for (x = 1; x < 31; x++) {
                    *mapEntry++ = text++ | 0xf000;
                }
                *mapEntry++ = 0xf000;
            }
            for (y = n + 4; y < 24; y++) {
                *mapEntry++ = 0xf000;
                for (x = 1; x < 31; x++) {
                    *mapEntry++ = text++ | 0xe000;
                }
                *mapEntry++ = 0xe000;
            }
            Palette_MakeGradient(BG_PALETTE(14), 0x7fff, 0x421);   /* white to dark grey */
            Palette_MakeGradient(BG_PALETTE(15), 0x3ff, 0x1f);     /* yellow to red */
            title->phaseTimer = 0;
            title->phaseLength = 0;
            title->phaseDone = 1;
        }
        break;

    case PHASE_WARNING:
        SET_PLANES(REG_DISPCNT, PLANE_BG0 | PLANE_BG3);
        break;

    case PHASE_WARNING_OUT:
        title->phaseTimer -= ONE_FRAME;
        n = -(title->phaseTimer << 3) / title->phaseLength;
        SET_PLANES(REG_DISPCNT, PLANE_BG3);
        SET_PLANES(REG_DB_DISPCNT, PLANE_BG3);
        G2x_SetPlaneBrightness(&REG_BLDCNT, PLANE_BG3, n);
        G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG3, n);
        if (title->phaseTimer <= 0) {
            REG_BG0CNT = (REG_BG0CNT & BGCNT_KEEP) | (BG_256_COLOURS | BG_MAP(28));
            Ov018_LoadBackground(BG_TITLE, LAYER_BG0, 0, 0);
            title->phaseTimer = 0;
            title->phaseLength = 0;
            title->phaseDone = 1;
        }
        break;

    case PHASE_ERASE:
        if (title->phaseTimer == 0) {
            char *tiles = G2_GetBG0CharPtr();
            u16 *entry = G2_GetBG0ScrPtr();

            Fill32(0, entry, MAP_SIZE);
            Fill32(0, tiles, 0x8000);
            Text_InitArea(&gTextState, 32, 24);
            Text_SetLanguage(getLanguage());
            Text_SetColours(14, 1);
            text = (int)GameText_Get(TEXT_INITIALISING);
            i = Text_GetWidth((char *)text, 14);
            if (i < SCREEN_WIDTH) {
                i = (SCREEN_WIDTH - i) >> 1;
            } else {
                i = 8;
            }
            Text_Draw(&gTextState, (char *)text, tiles + TILE_SIZE, i, 90, 14);
            int column, row, tile = 1;
            for (row = 0; row < 24; row++) {
                for (column = 0; column < 32; column++) {
                    *entry++ = tile | 0xe000;
                    tile++;
                }
            }
            Save_DeleteAll();
        }
        title->phaseTimer++;
        title->phaseDone = 1;
        break;
    }

    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&title->screens[i].manager, title->screens[i].sprites,
                (u16)counts[i]);
        }
    }

    switch (title->phase) {
    case PHASE_WAIT:
    case PHASE_LOGO_IN:
    case PHASE_HOLD:
    case PHASE_WHIRL:
    case PHASE_SUBTITLE_IN:
    case PHASE_FLASH:
    case PHASE_LOGO_OUT:
    case PHASE_LOAD_TITLE:
    case PHASE_SMALL_LOGO_IN:
    case PHASE_TITLE_FLASH:
        Ov018_CheckSkipTouch();
        break;
    case PHASE_MENU:
        Ov018_ReadMenuTouch();
        break;
    }
    if (Touch_IsHeld() == 0) {
        switch (title->phase) {
        case PHASE_WAIT:
        case PHASE_LOGO_IN:
        case PHASE_HOLD:
        case PHASE_WHIRL:
        case PHASE_SUBTITLE_IN:
        case PHASE_FLASH:
        case PHASE_LOGO_OUT:
        case PHASE_LOAD_TITLE:
        case PHASE_SMALL_LOGO_IN:
        case PHASE_TITLE_FLASH:
            Ov018_CheckSkipKeys();
            break;
        case PHASE_MENU:
            Ov018_ReadMenuKeys();
            break;
        case PHASE_WARNING:
            Ov018_ReadWarningKeys();
            break;
        }
    }

    if (title->skip == 1) {
        title->skip = 0;
        switch (title->phase) {
        case PHASE_WAIT:
        case PHASE_LOGO_IN:
        case PHASE_HOLD:
        case PHASE_WHIRL:
        case PHASE_SUBTITLE_IN:
        case PHASE_FLASH:
        case PHASE_LOGO_OUT:
        case PHASE_LOAD_TITLE:
        case PHASE_SMALL_LOGO_IN:
        case PHASE_TITLE_FLASH:
            startTimer(FRAMES(60));
            title->phase = PHASE_SKIP;
            title->phaseDone = 0;
            break;
        case PHASE_WARNING:
            startTimer(FRAMES(30));
            title->phase = PHASE_WARNING_OUT;
            break;
        }
    }

    if (title->phaseDone == 1) {
        title->phaseDone = 0;
        switch (title->phase) {
        case PHASE_START:
            startTimer(FRAMES(30));
            title->phase = PHASE_WAIT;
            break;
        case PHASE_WAIT:
            startTimer(FRAMES(30));
            title->phase = PHASE_LOGO_IN;
            break;
        case PHASE_LOGO_IN:
            startTimer(FRAMES(60));
            title->phase = PHASE_WHIRL;
            break;
        case PHASE_WHIRL:
            startTimer(FRAMES(30));
            title->phase = PHASE_SUBTITLE_IN;
            break;
        case PHASE_SUBTITLE_IN:
            startTimer(FRAMES(60));
            title->phase = PHASE_FLASH;
            break;
        case PHASE_FLASH:
            startTimer(FRAMES(90));
            title->phase = PHASE_HOLD;
            break;
        case PHASE_HOLD:
            startTimer(FRAMES(30));
            title->phase = PHASE_LOGO_OUT;
            break;
        case PHASE_LOGO_OUT:
            startTimer(FRAMES(90));
            title->phase = PHASE_LOAD_TITLE;
            break;
        case PHASE_LOAD_TITLE:
            startTimer(FRAMES(60));
            title->phase = PHASE_SMALL_LOGO_IN;
            break;
        case PHASE_SMALL_LOGO_IN:
            startTimer(FRAMES(90));
            title->phase = PHASE_TITLE_FLASH;
            break;
        case PHASE_TITLE_FLASH:
            startTimer(FRAMES(90));
            title->phase = PHASE_SHOW_MENU;
            break;
        case PHASE_SKIP:
            startTimer(FRAMES(90));
            title->phase = PHASE_MENU;
            break;
        case PHASE_SHOW_MENU:
            title->phase = PHASE_MENU;
            break;
        case PHASE_MENU:
            startTimer(FRAMES(60));
            title->phase = PHASE_CHOSEN;
            break;
        case PHASE_CHOSEN:
            if (title->choice == CHOICE_CONTINUE) {
                gSharedState.result = RESULT_CONTINUE;
                Sound_FadeOut(SOUND_GROUP(0), 30);
                Sound_FadeOut(SOUND_GROUP(3), 30);
                startTimer(FRAMES(30));
                title->phase = PHASE_END;
                finished = 1;
            } else if (title->onlyNewGame == 1) {
                gSharedState.result = RESULT_NEW_GAME;
                Sound_FadeOut(SOUND_GROUP(0), 30);
                Sound_FadeOut(SOUND_GROUP(3), 30);
                startTimer(FRAMES(30));
                title->phase = PHASE_END;
                finished = 1;
            } else {
                startTimer(FRAMES(60));
                title->phase = PHASE_WARNING_IN;
            }
            break;
        case PHASE_WARNING_IN:
            Sound_FadeOut(SOUND_GROUP(0), 0);
            Sound_FadeOut(SOUND_GROUP(3), 0);
            Sound_PlayEffect(SOUND_CHAIN, -1, 0, 1);
            title->phase = PHASE_WARNING;
            break;
        case PHASE_WARNING:
            gSharedState.result = RESULT_NEW_GAME;
            startTimer(0);
            title->phase = PHASE_ERASE;
            break;
        case PHASE_ERASE:
            startTimer(FRAMES(30));
            title->phase = PHASE_END;
            finished = 1;
            break;
        case PHASE_WARNING_OUT:
            title->choice = CHOICE_CONTINUE;
            startTimer(FRAMES(30));
            if (Sound_GetCurrentMusic() == -1) {
                Sound_SetCaptureEffect(0);
                Sound_PlayMusic(MUSIC_OPENING, 1, 0, -1);
            }
            title->phase = PHASE_SHOW_MENU;
            break;
        }
    } else if (title->phase == PHASE_MENU) {
        /* The music has ended: the scene does too, without a result. */
        if (Sound_GetCurrentMusic() == -1) {
            Sound_FadeOut(SOUND_GROUP(0), 0);
            Sound_FadeOut(SOUND_GROUP(3), 0);
            startTimer(FRAMES(30));
            title->phase = PHASE_END;
            finished = 1;
        }
    }
    return finished;
}

/* Fifth step: to black. */
int Ov018_FadeOutTitle(void) {
    Title *title = &gOv018_Title;
    int timer;
    int brightness;

    timer = gOv018_Title.phaseTimer - ONE_FRAME;
    gOv018_Title.phaseTimer = timer;
    if (timer < 0) {
        title->phaseTimer = 0;
    }
    brightness = -16 - -(title->phaseTimer << 4) / title->phaseLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (title->phaseTimer != 0) {
        return 0;
    }
    title->phaseTimer = 0;
    title->phaseLength = 0;
    title->phase = PHASE_MENU;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    *(u32 *)0x04000000 &= ~PLANES_MASK;
    *(u32 *)0x04001000 &= ~PLANES_MASK;
    startTimer(0);
    return 1;
}

/* Last step: cleans up and loads the saved game or starts a new one. */
int Ov018_FinishTitle(void) {
    Title *title = &gOv018_Title;
    int result;

    Ov018_FreeSpriteBanks(&gOv018_Title.animationFile, &gOv018_Title.cellFile);
    result = gSharedState.result;
    if (result == RESULT_NEW_GAME) {
        /* With a saved game, PHASE_ERASE has done it. */
        if (title->onlyNewGame == 1) {
            Save_DeleteAll();
        }
    } else if (result == RESULT_CONTINUE) {
        Save_Read();
    }
    VBlank_ClearCallback();
    Sound_SetCaptureEffect(1);
    return 1;
}
