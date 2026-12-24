/* The quiz: its screens, the ten rounds and the result.
 *
 * The lower screen shows the answers and is touched; it belongs to the main engine. The upper
 * screen shows the title and the question. A text is drawn into tiles first and becomes visible
 * when the tile map points to them, so there are pairs: Draw and Clear change the tiles, Show and
 * Hide the map.
 *
 * Times are in frames with 12 fraction bits, and so are the positions of sprites in pixels. */
#include "../game/ov020_core.h"

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_BG0CNT (*(volatile u16 *)0x04000008)
#define REG_BG1CNT (*(volatile u16 *)0x0400000a)
#define REG_BG2CNT (*(volatile u16 *)0x0400000c)
#define REG_BG3CNT (*(volatile u16 *)0x0400000e)
#define REG_BG2OFS (*(volatile u32 *)0x04000018)
#define REG_MASTER_BRIGHT ((u16 *)0x0400006c)
#define REG_POWCNT1 (*(volatile u16 *)0x04000304)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_BG0CNT (*(volatile u16 *)0x04001008)
#define REG_DB_BG1CNT (*(volatile u16 *)0x0400100a)
#define REG_DB_BG2CNT (*(volatile u16 *)0x0400100c)
#define REG_DB_BG3CNT (*(volatile u16 *)0x0400100e)
#define REG_DB_MASTER_BRIGHT ((u16 *)0x0400106c)

#define PLANES_MASK 0x1f00          /* of DISPCNT */
#define PLANES(planes) ((planes) << 8)
enum { PLANE_BG0 = 1, PLANE_BG1 = 2, PLANE_BG2 = 4, PLANE_BG3 = 8, PLANE_OBJ = 16 };

#define SPRITE_MAPPING_MASK 0x300010        /* of DISPCNT */
#define SPRITE_MAPPING_1D_128K 0x200010

/* BGCNT: where the tiles (steps of 0x4000) and the map (steps of 0x800) of a layer are. */
#define BGCNT_PRIORITY 3
#define BGCNT_KEEP 0x43                     /* the priority and the mosaic bit */
#define BG_TILES(n) ((n) << 2)
#define BG_MAP(n) ((n) << 8)
#define BG_256_COLOURS 0x80
#define BG_SLOT_PLUS_2 0x2000               /* extended palette slot 2 or 3 for BG0 and BG1 */

enum {
    VRAM_A = 1, VRAM_B = 2, VRAM_C = 4, VRAM_D = 8, VRAM_G = 0x40, VRAM_H = 0x80,
    VRAM_ALL_BANKS = 0x1ff
};

#define ATTR0_HIDDEN 0x200

#define ATTR2_PRIORITY_MASK 0xc00
#define ATTR2_PALETTE_MASK 0xf000

#define BG_PALETTE(n) ((u16 *)(0x05000000 + (n) * 0x20))
#define DB_BG_PALETTE(n) ((u16 *)(0x05000400 + (n) * 0x20))

/* A tile map has 32 columns of 16-bit entries: the tile and its palette. */
#define MAP_COLUMNS 32
#define MAP_ROW_SIZE (MAP_COLUMNS * 2)
#define MAP_OFFSET(x, y) (((y) * MAP_COLUMNS + (x)) * 2)
#define MAP_PALETTE(n) ((n) << 12)
enum { CURSOR_PALETTE = 12, DIMMED_PALETTE = 14, TEXT_PALETTE = 15 };

/* The texts, in tiles of 0x20 bytes. A page of the question has 18 rows, and the next page starts
 * 17 rows further. */
#define TITLE_TILE 1
#define TITLE_COLUMNS 28
#define TITLE_ROWS 3
#define QUESTION_TILE (TITLE_TILE + TITLE_COLUMNS * TITLE_ROWS)
#define QUESTION_COLUMNS 27
#define PAGE_ROWS 18
#define PAGE_STEP 17
#define ANSWER_COLUMNS 25
#define ANSWER_ROWS 4
#define ANSWER_SIZE (ANSWER_COLUMNS * ANSWER_ROWS * 0x20)
#define ANSWER_SPACING 40                   /* pixels from one answer to the next */

#define FX(n) ((n) << 12)
#define ONE_FRAME FX(1)
#define FRAMES(n) FX(n)

enum { KEY_A = 0x1, KEY_UP = 0x40, KEY_DOWN = 0x80, KEY_Y = 0x800 };

#define ROUNDS 10
#define NO_ANSWER 0xffff            /* the time ran out */

/* Quiz.answers: 0 and 1 are the two right answers of a question, 2 to 5 the wrong ones. */
#define LAST_RIGHT_ANSWER 1

/* The parts of a question for Ov020_ReadQuizText. An answer is PART_ANSWERS + its number in
 * Quiz.answers. */
enum {
    PART_QUESTION,
    PART_ANSWERS,
    PART_SECOND_RIGHT_ANSWER,
    PART_FOURTH_WRONG_ANSWER = 6,
    QUESTION_PARTS
};

#define QUESTION_NUMBERS 262        /* question 0 is empty */
#define FIRST_UNUSED_QUESTION 81    /* these five are never asked; the reason is not known */
#define LAST_UNUSED_QUESTION 85

/* Quiz.phase */
enum {
    PHASE_FADE_IN,
    PHASE_CLEAR,
    PHASE_TITLE,
    PHASE_FILL_TIME,
    PHASE_QUESTION,
    PHASE_ANSWERS,
    PHASE_CHOOSE,
    PHASE_CHOSEN,
    PHASE_SOLUTION,
    PHASE_RESULT,
    PHASE_FADE_OUT
};

/* gOv020_BgFiles */
enum {
    BACKGROUND_UPPER,
    BACKGROUND_FOUR_ANSWERS_FRONT,
    BACKGROUND_FOUR_ANSWERS_BACK,
    BACKGROUND_THREE_ANSWERS_FRONT,
    BACKGROUND_THREE_ANSWERS_BACK,
    BACKGROUND_CURSOR
};

/* The two sprite sets: /Quiz/quiz and /Quiz/quiz_ue. */
enum { SPRITES_LOWER, SPRITES_UPPER };

/* Where the sprite library puts a picture or palette. */
enum { VRAM_2D_MAIN = 1, VRAM_2D_SUB = 2 };

/* The cells of the lower sprite set. */
enum {
    CELL_PAGE_BUTTON,
    CELL_PAGE_BUTTON_DOWN,
    CELL_CIRCLE,                    /* right */
    CELL_CROSS,                     /* wrong */
    CELL_TIME_FIRST,
    CELL_TIME_MIDDLE,
    CELL_TIME_LAST,
    CELL_BLUE_BAR,
    CELL_YELLOW_BAR,
    CELL_FRAME
};

/* Texts of the game, and the numbers of titles the player can win. */
enum { TEXT_QUESTION_NUMBER = 0x6eb, TEXT_RESULT = 0x6ec };
enum { TITLE_STUDY_KING = 16, TITLE_ELITE_DUELIST = 17 };

/* Sound effects: 49 + the number of the archive of that name in sound_data.sdat. */
enum {
    SOUND_CARD_OPEN = 0x35,
    SOUND_CURSOR = 0x38,
    SOUND_DECIDE = 0x3a,
    SOUND_QUESTION1 = 0x94,
    SOUND_QUESTION2 = 0x95,
    SOUND_HURRY = 0x96,
    SOUND_QUIZ_YES = 0xbd,
    SOUND_QUIZ_NO = 0xbe
};

/* The spirits that help in a quiz, and the size of the table: entry 0 and spirits 1 to 16. */
enum { SPIRIT_MORE_TIME = 2, SPIRIT_EASIER = 8, SPIRITS = 17 };

/* A sprite as the hardware wants it. */
typedef struct {
    u16 attr0, attr1, attr2;
    u16 affine;
} Sprite;

/* Hands out sprite numbers while a frame is being built. */
typedef struct {
    int screen;
    u16 first, last, next;
    u16 firstAffine, lastAffine, nextAffine;
    u16 id;
    int copyWhole;
    int unk18;
} SpriteManager;

typedef struct {
    SpriteManager manager;
    Sprite sprites[128];
} Screen;

/* Plays the frames of an animation. */
typedef struct {
    void *frame;
    int backwards;
    int active;
    int time;
    int speed;
    int mode;
    void *sequence;
    int callback[4];
} AnimationControl;                 /* 0x2c bytes */

typedef struct {
    AnimationControl control;
    int cell;                       /* 0x2c: the one to draw now */
    void *cellBank;
    int unk34[4];
    short x, y;                     /* 0x44 */
    int unk48[3];
} CellAnimation;                    /* 0x54 bytes */

typedef struct AnimationBank AnimationBank;
typedef int CellBank;

typedef struct {
    const void *functions;
    int heap;
    int alignment;
    int unk0c;
} Allocator;

typedef struct {
    int unk00[18];
} File;

typedef struct {
    int phase;
    int gameText[15];               /* 0x004: the loaded texts of the game, first their language */
    Screen screens[2];              /* 0x040: lower, upper */
    int phaseLength, phaseTimer;    /* 0x878 */
    int timeLimit, timeLeft;        /* 0x880: to answer */
    int moveLength, moveTimer;      /* 0x888: of the cursor on its way to another answer */
    int questionRows, questionPage; /* 0x890: rows of tiles */
    int cursor, previousCursor;     /* 0x898: an answer on the screen, from 0 */
    u16 cursorColours[16];          /* 0x8a0 */
    int hueTimer, huePeriod;        /* 0x8c0: while the colours of the cursor cycle */
    int round;                      /* 0x8c8: from 1 */
    u16 answerCounts[ROUNDS];       /* 0x8cc: 3 or 4 in each round */
    AnimationControl unusedControl; /* 0x8e0: set up, but never used */
    void *animationFiles[2];        /* 0x90c: for each sprite set */
    void *cellFiles[2];
    AnimationBank *animationBanks[2]; /* 0x91c */
    CellBank *cellBanks[2];         /* 0x924 */
    CellAnimation animations[2];    /* 0x92c */
    u16 questions[ROUNDS];          /* 0x9d4 */
    u16 answers[ROUNDS][4];         /* 0x9e8: what each place on the screen shows */
    u16 chosen[ROUNDS];             /* 0xa38: a place on the screen, or NO_ANSWER */
    int *textIndex;                 /* 0xa4c: the file with the place of every text */
    unsigned pageButtonDown : 1;    /* 0xa50 */
    unsigned unused : 1;
    unsigned phaseDone : 1;
    unsigned hasPages : 1;
    unsigned turnPage : 1;
    unsigned cursorVisible : 1;
    unsigned pageButtonTouched : 1;
    unsigned answerTouched : 1;
    unsigned timeIsShort : 1;
} Quiz;                             /* 0xa54 bytes: Ov020_InitQuiz clears it in one call */

typedef struct {
    int offset, size;
} TextPlace;

/* A background to load. */
typedef struct {
    void *file;
    char pad04[8];
    int tileOffset;                 /* in the memory of the layer */
    u16 paletteOffset;
    u16 pad12;
    u16 layer;                      /* bits 0 to 3; bit 4: use an extended palette */
    u16 pad16;
    int unk18;                      /* bits 14 to 16: the slot of the extended palette */
    char pad1c[0xc];
} BackgroundLoad;

enum { LAYER_BG0 = 0, LAYER_BG2 = 2, LAYER_BG3 = 3, LAYER_DB_BG3 = 8 };
#define LAYER_MASK 0xf
#define EXTENDED_PALETTE 0x10
#define EXTENDED_SLOT(n) ((n) << 14)

/* The state of the text functions; width and height are in tiles. */
typedef struct {
    u32 width, height;
    char pad08[0x14];
    u32 unk1c_0 : 8, : 24;
    u32 : 23, unk20_23 : 1, : 8;
    u32 : 8, unk24_8 : 4, unk24_12 : 4, : 1, unk24_17 : 4, : 11;
} TextState;

typedef struct {
    u16 level;
    u16 unk02[3];
} Spirit;

/* The saved game. */
typedef struct {
    int unk00;
    u32 language : 3, : 29;
    char pad008[0xa5c];
    u32 unka64;                     /* bits 20 to 24: the spirit that is with the player */
    char pada68[0x10];
    Spirit spirits[SPIRITS];        /* 0xa78 */
    char padb00[0xfb8];
    u32 questionsSeen[10];          /* 0x1ab8: one bit for each question */
    u32 questionsSolved[10];
    u16 perfectQuizzes;             /* 0x1b08 */
} Save;

#define ACTIVE_SPIRIT(save) (((save).unka64 & 0x1f00000) >> 20)

/* Defined here because the compiler reaches the later ones through the first, which it only does
 * for variables of the same file. */
Allocator gOv020_Allocator = {0};
int gOv020_PaletteProxy[5] = {0};
int gOv020_ImageProxy[9] = {0};
Quiz gOv020_Quiz = {0};

extern void *gOv020_BgFiles[6];
/* One table {ncgr, nclr, nanr, ncer}[2] of paths, reached through a label for each column. */
extern struct {
    int file;
    int unk04[3];
} gOv020_SpriteNcgrFiles[], gOv020_SpriteNclrFiles[], gOv020_SpriteNanrFiles[],
    gOv020_SpriteNcerFiles[];
extern const u16 gOv020_WrongAnswerTexts[4];
extern const int gOv020_AnimationCounts[2];
extern const char gOv020_ResultNumberFormat[];  /* "(%d)" in wide brackets */

extern struct {
    char pad00[0x52];
    u16 held, pressed;
} gKeys;                                /* the keys */
extern struct {
    char pad00[0x3c];
    int result;                                 /* of the quiz: how many answers were right */
} gSharedState;
extern struct {
    char pad00[0x1c];
    int heap;
} data_02104e3c;
extern Save gSave;
extern TextState gTextState;

/* Memory and files. In spite of their names the Task_ functions are the allocator: PostLocked
 * allocates, Invoke and InvokeLocked free. */
extern void Fill32(int value, void *dest, int size);
extern void MIi_CpuClear16(int value, void *dest, int size);         /* fills 16 bits at a time */
extern void MIi_CpuClearFast(int value, void *dest, int size);         /* fills 32 bytes at a time */
extern void MIi_CpuCopy16(const void *src, void *dest, int size);   /* copies 16 bits at a time */
extern void DC_FlushRange(void *start, int size);                   /* flushes the data cache */
extern void *Task_PostLocked(int size, int align, int flags);
extern void Task_Invoke(void *block);
extern void Task_InvokeLocked(void *block);
extern void NNS_FndInitAllocatorForExpHeap(Allocator *allocator, int heap, int alignment);
extern void *File_Load(void *path, int align, int flags);   /* loads a file into new memory */
extern void FS_InitFile(File *file);                              /* initialises */
extern int FS_OpenFile(File *file, const char *path);             /* opens */
extern int FS_SeekFile(File *file, int offset, int origin);       /* seeks */
extern int File_Read(File *file, void *dest, int size);         /* reads */
extern int FS_CloseFile(File *file);                               /* closes */

/* Texts */
extern char *STD_CopyString(char *dest, const char *src);
extern int sprintf(char *dest, const char *format, ...);      /* sprintf */
extern int CardData_SetWork(int *gameText);        /* gives the texts of the game a place to live */
extern void CardData_Load(int language);        /* loads them */
extern char *GameText_Get(int id);             /* a text of the game */
extern void Text_LoadHalfWidthFonts(int fonts);           /* loads fonts, one bit for each */
extern void Palette_MakeGradient(u16 *palette, u16 to, u16 from);  /* 16 steps between two colours */
extern void Text_SetColours(u32 colour, u32 shadow);
extern void Text_InitArea(TextState *text, int width, int height);  /* starts an area of tiles */
extern void Text_SetLanguage(int language);        /* 0 for Japanese letters */
extern void Text_GetEndPoint(TextState *text, int *x, int *y);         /* where the text ended */
extern int Text_IsFinished(TextState *text);      /* did all of it fit? */
extern int Text_GetWidth(char *string, int size);                   /* the width in pixels */
extern int Text_Measure(TextState *text, char *string, int x, int y, int size);    /* measures */
extern void Text_DrawWithDropShadow(TextState *text, char *string, char *dest, int x, int y, int size);
extern void Text_DrawWithOutline(TextState *text, char *string, char *dest, int x, int y, int size);

/* Touch screen */
extern void Touch_GetPoint(int *x, int *y);      /* the touched point */
extern u32 Touch_IsPressed(void);                 /* touched since the last frame */
extern void *Touch_IsHeldRaw(void);               /* touched now */
extern u32 Touch_IsReleased(void);                 /* let go since the last frame */

/* Sound */
extern int Sound_PlayEffect(int sound, int b, int c, int d);   /* plays a sound effect */
extern int Sound_PlayMusic(int music, int b, int c, int d);   /* starts music */
extern int Sound_FadeOut(u32 group, int frames);            /* fades a group of sounds out */

/* Backgrounds and sprites */
extern int GraphicsLoad_Init(BackgroundLoad *load);             /* clears a request */
extern int GraphicsLoad_Run(BackgroundLoad *load);             /* does what it says */
extern void *SpriteFile_LoadPicture(void **picture, int file);       /* loads an ncgr file */
extern void *SpriteFile_LoadPalette(void **colours, int file);       /* loads an nclr file */
extern int SpriteFile_LoadAnimations(AnimationBank **bank, int file);   /* loads an nanr file */
extern int SpriteFile_LoadCells(CellBank **bank, int file);        /* loads an ncer file */
extern void NNS_G2dInitImageProxy(int *proxy);
extern void NNS_G2dInitImagePaletteProxy(int *proxy);
extern void NNS_G2dLoadImage1DMapping(void *picture, int offset, int vram, int *proxy);   /* to video memory */
extern void NNS_G2dLoadPalette(void *colours, int offset, int vram, int *proxy);   /* the same */
extern int NNS_G2dGetAnimSequenceByIdx(AnimationBank *bank, u32 index);
extern int NNS_G2dGetCellDataByIdx(CellBank *bank, u32 index);
extern void NNS_G2dInitAnimCtrl(AnimationControl *control);       /* initialises */
extern void NNS_G2dInitCellAnimation(CellAnimation *animation, int sequence, CellBank *bank);
extern void NNS_G2dSetCellAnimationSpeed(CellAnimation *animation, int speed);
extern int NNS_G2dTickCellAnimation(CellAnimation *animation, int frames);
extern u32 NNS_G2dMakeCellToOams(Sprite *out, u32 count, int cell, void *matrix, int *position,
    u16 affine, int doubleSize);
extern void NNS_G2dInitOamManagerModule(void);                            /* empties both lists of sprites */
extern int func_0207f050(SpriteManager *manager, u16 first, u16 count, int screen); /* sets up */
extern int NNS_G2dGetOamManagerOamCapacity(SpriteManager *manager);           /* how many sprites are free */
extern int NNS_G2dEntryOamManagerOam(SpriteManager *manager, Sprite *sprites, u16 count);       /* adds */
extern void NNS_G2dApplyOamManagerToHW(SpriteManager *manager);          /* sends the last frame */
extern void NNS_G2dResetOamManagerBuffer(SpriteManager *manager);          /* starts a new frame */

/* Screens and video memory */
extern char *Vram_GetBankBaseCD(void);          /* tiles of BG0 of the sub engine */
extern void *G2S_GetBG0ScrPtr(void);               /* map of BG0 of the sub engine */
extern int G2_GetBG1CharPtr(void);                 /* tiles of BG1 of the main engine */
extern void *G2_GetBG1ScrPtr(void);               /* map of BG1 of the main engine */
extern void Screen_Reset(void);                /* resets the video memory and the scrolling */
extern void SpriteList_Create(int engines);
extern void GXx_SetMasterBrightness_(u16 *reg, int value); /* brightness, -16 (black) to 16 */
extern void GX_SetGraphicsMode(u32 display, u32 bgMode, u32 use3d);
extern void GX_DispOn(void);                /* main engine on */
extern void GX_SetBankForLCDC(int banks);           /* video memory for the processor */
extern int func_0208cba8(void);                 /* and no longer */
extern void GX_SetBankForBG(int banks);           /* for backgrounds of the main engine */
extern void GX_SetBankForOBJ(int banks);           /* for its sprites */
extern void GX_SetBankForSubBG(int banks);           /* for backgrounds of the sub engine */
extern void GX_SetBankForSubOBJ(int banks);           /* for its sprites */
extern void GX_SetBankForBGExtPltt(int banks);           /* for extended palettes of the main engine */
extern void GX_SetBankForSubBGExtPltt(int banks);           /* for those of the sub engine */

extern int func_020a9828(void);                 /* rand */
extern void PlayerTitle_Unlock(int title);

void Ov020_LoadSpriteGraphics(int set, int vram, int pictureOffset, int coloursOffset);

/* Reads one part of a question. Without dest it only returns the size. */
int Ov020_ReadQuizText(int question, int part, char *dest) {
    File file;
    char path[0x40];
    int *row;
    TextPlace *place;
    int offset, size;

    /* The index has a row for each question, with an offset and a size for each of its parts. */
    row = gOv020_Quiz.textIndex + question * (QUESTION_PARTS * 2);
    place = (TextPlace *)(row + part * 2);
    offset = place->offset;
    size = place->size;

    if (dest == 0) {
        return size;
    }

    if (size <= 0) {
        *dest = 0;
    } else {
        FS_InitFile(&file);
        Ov020_MakeQuizPath(path, part + QUIZ_FILE_TEXTS);
        FS_OpenFile(&file, path);
        FS_SeekFile(&file, offset, 0);
        DC_FlushRange(dest, 0x200);
        File_Read(&file, dest, size);
        FS_CloseFile(&file);
    }

    return size;
}

int Ov020_IsTouchInRect(int left, int top, int width, int height) {
    int x, y;

    Touch_GetPoint(&x, &y);
    if (x >= left && y >= top && x <= left + width && y <= top + height) {
        return 1;
    }
    return 0;
}

/* The place of the answer that is touched, or -1. */
int Ov020_GetTouchedAnswer(void) {
    Quiz *q = &gOv020_Quiz;

    if (q->answerCounts[q->round - 1] == 4) {
        int i, y;
        for (i = 0, y = 28; i < 4; i++, y += ANSWER_SPACING) {
            if (Ov020_IsTouchInRect(8, y, 240, 36) == 1) {
                return i;
            }
        }
    } else if (q->answerCounts[q->round - 1] == 3) {
        int y, i;
        for (i = 0, y = 28; i < 3; i++, y += ANSWER_SPACING) {
            if (Ov020_IsTouchInRect(8, y, 240, 36) == 1) {
                return i;
            }
        }
    }
    return -1;
}

/* Appends the sprites of one cell to a list and returns their number. The sprites keep their own
 * priority or palette when that argument is negative. */
u32 Ov020_AddCellSprites(SpriteManager *manager, Sprite **out, int cell, int *position,
    int priority, int palette) {
    u32 count = NNS_G2dMakeCellToOams(*out, (u16)NNS_G2dGetOamManagerOamCapacity(manager), cell, 0, position, 0, 0);

    if (count != 0) {
        Sprite *sprite = *out;
        u32 i;
        if (priority >= 0 && priority != ((sprite->attr2 & ATTR2_PRIORITY_MASK) >> 10)) {
            for (i = 0; i < count; i++, sprite++) {
                sprite->attr2 = (sprite->attr2 & ~ATTR2_PRIORITY_MASK) | (priority << 10);
            }
        }
        sprite = *out;
        if (palette >= 0 && palette != ((sprite->attr2 & ATTR2_PALETTE_MASK) >> 12)) {
            for (i = 0; i < count; i++, sprite++) {
                sprite->attr2 &= ~ATTR2_PALETTE_MASK;
                sprite->attr2 |= palette << 12;
            }
        }
    }
    *out += count;
    return count;
}

/* Loads the cursor, a layer in front of the others, and keeps a copy of its colours. */
void Ov020_LoadCursorBg(void) {
    BackgroundLoad load;
    void *file = File_Load(gOv020_BgFiles[BACKGROUND_CURSOR], 4, 0);

    GraphicsLoad_Init(&load);
    load.layer = (load.layer & ~LAYER_MASK) | LAYER_BG2;
    load.unk18 = load.unk18 & ~EXTENDED_SLOT(7);
    load.file = file;
    load.tileOffset = 0x20;
    load.paletteOffset = CURSOR_PALETTE * 0x20;
    load.layer = load.layer & ~EXTENDED_PALETTE;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
    MIi_CpuCopy16(BG_PALETTE(CURSOR_PALETTE), gOv020_Quiz.cursorColours, 0x20);
}

/* Puts the cursor on an answer, or on its way there. Its colours cycle when time is short. */
void Ov020_UpdateCursor(int answer) {
    Quiz *q = &gOv020_Quiz;
    int y = answer * ANSWER_SPACING + 24;

    if (gOv020_Quiz.moveLength > 0) {
        int distance = (q->previousCursor - answer) * ANSWER_SPACING;
        int left;
        q->moveTimer -= ONE_FRAME;
        if (q->moveTimer < 0) {
            q->moveTimer = 0;
        }
        left = q->moveTimer;
        y += distance * left / q->moveLength;
        if (left == 0) {
            q->moveLength = 0;
        }
    }
    /* Scrolls the layer: 4 pixels to the right and y down. */
    REG_BG2OFS = ((-y << 16) & 0x01ff0000) | 0x1fc;

    if (!q->timeIsShort) {
        MIi_CpuCopy16(q->cursorColours, BG_PALETTE(CURSOR_PALETTE), 0x20);
    } else {
        q->hueTimer -= ONE_FRAME;
        if (q->hueTimer < 0) {
            q->hueTimer = q->huePeriod;
        }
        Ov020_RotateHues(q->cursorColours, BG_PALETTE(CURSOR_PALETTE),
            ((u32)(u16)(q->hueTimer * 360 / q->huePeriod) << 16) | 16);
    }
}

void Ov020_LoadUpperBg(void) {
    BackgroundLoad load;
    void *file = File_Load(gOv020_BgFiles[BACKGROUND_UPPER], 4, 0);

    GraphicsLoad_Init(&load);
    load.layer = (load.layer & ~LAYER_MASK) | LAYER_DB_BG3;
    load.unk18 = (load.unk18 & ~EXTENDED_SLOT(7)) | EXTENDED_SLOT(3);
    load.file = file;
    load.layer = load.layer | EXTENDED_PALETTE;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}

/* The picture for three or four answers has two layers: this one is in front of the texts. */
void Ov020_LoadAnswerBg0(int answers) {
    BackgroundLoad load;
    void *file;

    if (answers == 3) {
        file = File_Load(gOv020_BgFiles[BACKGROUND_THREE_ANSWERS_FRONT], 4, 0);
    } else {
        file = File_Load(gOv020_BgFiles[BACKGROUND_FOUR_ANSWERS_FRONT], 4, 0);
    }
    GraphicsLoad_Init(&load);
    load.layer = load.layer & ~LAYER_MASK;      /* LAYER_BG0 */
    load.unk18 = (load.unk18 & ~EXTENDED_SLOT(7)) | EXTENDED_SLOT(2);
    load.file = file;
    load.layer = load.layer | EXTENDED_PALETTE;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}

/* And this one is behind everything. */
void Ov020_LoadAnswerBg3(int answers) {
    BackgroundLoad load;
    void *file;

    if (answers == 3) {
        file = File_Load(gOv020_BgFiles[BACKGROUND_THREE_ANSWERS_BACK], 4, 0);
    } else {
        file = File_Load(gOv020_BgFiles[BACKGROUND_FOUR_ANSWERS_BACK], 4, 0);
    }
    GraphicsLoad_Init(&load);
    load.layer = (load.layer & ~LAYER_MASK) | LAYER_BG3;
    load.unk18 = load.unk18 & ~EXTENDED_SLOT(7);
    load.file = file;
    load.layer = load.layer & ~EXTENDED_PALETTE;
    load.tileOffset = 0;
    load.paletteOffset = 13 * 0x20;
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}

/* Draws "Question 1" and so on, or "Result" after the last round. */
void Ov020_DrawTitle(void) {
    char title[0x40];
    Quiz *q = &gOv020_Quiz;
    char *tiles = Vram_GetBankBaseCD();
    int width;

    Fill32(0, title, 0x40);
    if (gOv020_Quiz.round <= ROUNDS) {
        sprintf(title, GameText_Get(TEXT_QUESTION_NUMBER), q->round);
    } else {
        STD_CopyString(title, GameText_Get(TEXT_RESULT));
    }
    Text_InitArea(&gTextState, TITLE_COLUMNS, TITLE_ROWS);
    Text_SetLanguage(gSave.language);
    gTextState.unk20_23 = 0;
    width = Text_GetWidth(title, 14);
    Text_SetColours(15, 1);
    Text_DrawWithOutline(&gTextState, title, tiles + TITLE_TILE * 0x20,
        (TITLE_COLUMNS * 8 - width) >> 1, 4, 14);
}

void Ov020_HideTitle(void) {
    char *entry = (char *)G2S_GetBG0ScrPtr() + MAP_OFFSET(2, 1);
    int i;

    for (i = 0; i < TITLE_ROWS; i++) {
        MIi_CpuClear16(0, entry, TITLE_COLUMNS * 2);
        entry += MAP_ROW_SIZE;
    }
}

void Ov020_ClearTitle(void) {
    Fill32(0, Vram_GetBankBaseCD() + TITLE_TILE * 0x20, TITLE_COLUMNS * TITLE_ROWS * 0x20);
}

void Ov020_ShowTitle(void) {
    char *entry;
    int tile;
    int x;
    int y;

    entry = (char *)G2S_GetBG0ScrPtr() + MAP_OFFSET(2, 1);
    tile = TITLE_TILE;
    for (y = 0; y < TITLE_ROWS; y++) {
        for (x = 0; x < TITLE_COLUMNS; x++) {
            *(u16 *)entry = tile | MAP_PALETTE(TEXT_PALETTE);
            entry += 2;
            tile++;
        }
        entry += MAP_ROW_SIZE - TITLE_COLUMNS * 2;
    }
}

/* Draws the whole question, also what does not fit on the first page. */
void Ov020_DrawQuestion(int question) {
    Quiz *q = &gOv020_Quiz;
    int size;
    char *text;
    char *rawText;
    char *tiles;
    int endX, endY;

    tiles = Vram_GetBankBaseCD();
    size = (Ov020_ReadQuizText(question, PART_QUESTION, 0) + 4) & ~3;
    Fill32(0, rawText = Task_PostLocked(size, 4, 0), size);
    Ov020_ReadQuizText(question, PART_QUESTION, rawText);
    size = (Ov020_ExpandNameCodes(0, (signed char *)rawText) + 4) & ~3;
    text = Task_PostLocked(size, 4, 0);
    Fill32(0, text, size);
    Ov020_ExpandNameCodes(text, (signed char *)rawText);

    /* Measure how many rows of tiles it takes. */
    Text_InitArea(&gTextState, QUESTION_COLUMNS, 0x100);
    Text_SetLanguage(gSave.language);
    gTextState.unk20_23 = 0;
    gTextState.unk24_8 = 1;
    gTextState.unk24_12 = 1;
    Text_Measure(&gTextState, text, 1, 1, 14);
    Text_GetEndPoint(&gTextState, &endX, &endY);
    if (endX > 1) {
        endY += 14;
    }
    q->questionRows = (endY + 7) >> 3;

    Text_InitArea(&gTextState, QUESTION_COLUMNS, q->questionRows);
    Text_SetLanguage(gSave.language);
    Text_SetColours(15, 1);
    gTextState.unk24_8 = 0;
    gTextState.unk24_12 = 0;
    Text_DrawWithDropShadow(&gTextState, text, tiles + QUESTION_TILE * 0x20, 1, 1, 14);
    Task_InvokeLocked(text);
    Task_InvokeLocked(rawText);
}

void Ov020_HideQuestion(void) {
    char *entry = (char *)G2S_GetBG0ScrPtr() + 3 * 2 + 4 * MAP_ROW_SIZE;
    int i;

    for (i = 0; i < PAGE_ROWS; i++) {
        MIi_CpuClear16(0, entry, QUESTION_COLUMNS * 2);
        entry += MAP_ROW_SIZE;
    }
}

void Ov020_ClearQuestion(void) {
    char *tiles = Vram_GetBankBaseCD();

    MIi_CpuClear16(0, tiles + QUESTION_TILE * 0x20,
        gOv020_Quiz.questionRows * (QUESTION_COLUMNS * 0x20));
}

/* Shows a page of the question and returns its number: after the last page comes the first. The
 * last row of a page is the first of the next. */
int Ov020_ShowQuestionPage(int page) {
    Quiz *q = &gOv020_Quiz;
    char *entry = (char *)G2S_GetBG0ScrPtr() + MAP_OFFSET(3, 4);
    int tile = QUESTION_TILE;
    int total = gOv020_Quiz.questionRows;
    int remainder = total % PAGE_STEP;
    int rows;
    int y, x;

    page = page % ((total - remainder) / PAGE_STEP + 1);
    tile += page * (PAGE_STEP * QUESTION_COLUMNS);
    if (total - page * PAGE_STEP < PAGE_ROWS) {
        rows = q->questionRows - page * PAGE_STEP;
    } else {
        rows = PAGE_ROWS;
    }
    for (y = 0; y < rows; y++) {
        for (x = 0; x < QUESTION_COLUMNS; x++) {
            *(u16 *)entry = tile | MAP_PALETTE(TEXT_PALETTE);
            entry += 2;
            tile++;
        }
        entry += MAP_ROW_SIZE - QUESTION_COLUMNS * 2;
    }
    for (; y < PAGE_ROWS; y++) {
        MIi_CpuClear16(0, entry, QUESTION_COLUMNS * 2);
        entry += MAP_ROW_SIZE;
    }
    return page;
}

/* Draws an answer: in the middle if it fits on one line, in a smaller size if two are too few. */
void Ov020_DrawAnswer(int place, int question, int answer) {
    int offset;
    char *tiles;
    int size;
    char *rawText;
    char *text;
    int y;
    int textSize;

    tiles = (char *)G2_GetBG1CharPtr() + 0x20;
    offset = place * ANSWER_SIZE;
    size = (Ov020_ReadQuizText(question, answer + PART_ANSWERS, 0) + 4) & ~3;
    rawText = Task_PostLocked(size, 4, 0);
    Fill32(0, rawText, size);
    Ov020_ReadQuizText(question, answer + PART_ANSWERS, rawText);
    size = (Ov020_ExpandNameCodes(0, (signed char *)rawText) + 4) & ~3;
    text = Task_PostLocked(size, 4, 0);
    Fill32(0, text, size);
    Ov020_ExpandNameCodes(text, (signed char *)rawText);

    Text_SetLanguage(gSave.language);
    gTextState.unk20_23 = 0;
    if (Text_GetWidth(text, 14) + 2 <= ANSWER_COLUMNS * 8) {
        y = 9;
    } else {
        y = 1;
    }
    Text_InitArea(&gTextState, ANSWER_COLUMNS, ANSWER_ROWS);
    Text_SetLanguage(gSave.language);
    Text_SetColours(15, 1);
    textSize = 14;
    Text_Measure(&gTextState, text, 2, y, textSize);
    if (Text_IsFinished(&gTextState) == 0) {
        textSize = 12;
    }
    Text_DrawWithOutline(&gTextState, text, tiles + offset, 1, y, textSize);
    Task_InvokeLocked(text);
    Task_InvokeLocked(rawText);
}

/* In the next four functions the first argument, the number of answers, is not used. */
void Ov020_ShowAnswer(int count, int place) {
    int map = (int)G2_GetBG1ScrPtr();
    int entry = (place * 5 + 4) * MAP_COLUMNS + 5;
    int tile = 1;
    int x, y;

    tile += place * (ANSWER_COLUMNS * ANSWER_ROWS);
    entry = map + entry * 2;
    for (y = 0; y < ANSWER_ROWS; y++) {
        for (x = 0; x < ANSWER_COLUMNS; x++) {
            *(u16 *)entry = tile | MAP_PALETTE(TEXT_PALETTE);
            entry += 2;
            tile++;
        }
        entry += MAP_ROW_SIZE - ANSWER_COLUMNS * 2;
    }
}

void Ov020_HideAnswer(int count, int place) {
    u16 *entry = (u16 *)G2_GetBG1ScrPtr() + ((place * 5 + 4) * MAP_COLUMNS + 5);
    int i;

    for (i = 0; i < ANSWER_ROWS; i++) {
        MIi_CpuClear16(0, entry, ANSWER_COLUMNS * 2);
        entry += MAP_COLUMNS;
    }
}

void Ov020_ClearAnswer(int count, int place) {
    Fill32(0, (char *)G2_GetBG1CharPtr() + 0x20 + place * ANSWER_SIZE, ANSWER_SIZE);
}

/* Like Ov020_ShowAnswer, in grey: for the wrong answers. */
void Ov020_ShowAnswerDimmed(int count, int place) {
    int map = (int)G2_GetBG1ScrPtr();
    int entry = (place * 5 + 4) * MAP_COLUMNS + 5;
    int tile = 1;
    int x, y;

    tile += place * (ANSWER_COLUMNS * ANSWER_ROWS);
    entry = map + entry * 2;
    for (y = 0; y < ANSWER_ROWS; y++) {
        for (x = 0; x < ANSWER_COLUMNS; x++) {
            *(u16 *)entry = tile | MAP_PALETTE(DIMMED_PALETTE);
            entry += 2;
            tile++;
        }
        entry += MAP_ROW_SIZE - ANSWER_COLUMNS * 2;
    }
}

/* Draws the number of a round, from 0, on the page with the results: two columns of five. With -1
 * it prepares that page. */
void Ov020_DrawResultNumber(int round) {
    char *tiles = Vram_GetBankBaseCD();
    char text[12];

    gOv020_Quiz.questionRows = PAGE_ROWS;
    Text_InitArea(&gTextState, QUESTION_COLUMNS, PAGE_ROWS);
    Text_SetLanguage(0);
    Text_SetColours(15, 1);
    if (round < 0) {
        NNS_G2dInitImageProxy(gOv020_ImageProxy);
        NNS_G2dInitImagePaletteProxy(gOv020_PaletteProxy);
        /* The marks are in the lower set, but appear on the upper screen here. */
        Ov020_LoadSpriteGraphics(SPRITES_LOWER, VRAM_2D_SUB, 0, 0);
        Ov020_ShowQuestionPage(0);
        return;
    }
    if (round >= ROUNDS) {
        round = ROUNDS - 1;
    }
    Fill32(0, text, 12);
    sprintf(text, gOv020_ResultNumberFormat, round + 1);
    Text_DrawWithDropShadow(&gTextState, text, tiles + QUESTION_TILE * 0x20,
        (round * 2 / ROUNDS) * 108 + 1, (round % 5) * 28 + 8, 14);
}

/* Adds a mark, right or wrong, for each round up to and including lastRound (from 0). */
int Ov020_AddResultMarks(int lastRound, SpriteManager *manager, Sprite **out) {
    Quiz *q = &gOv020_Quiz;
    int total = 0;
    int i;
    int position[2];
    int answer;
    int cell;

    if (lastRound < 0) {
        lastRound = 0;
    } else if (lastRound >= ROUNDS) {
        lastRound = ROUNDS - 1;
    }
    for (i = 0; i <= lastRound; i++) {
        answer = q->chosen[i] == NO_ANSWER ? NO_ANSWER : q->answers[i][q->chosen[i]];
        position[0] = FX(72 + (i * 2 / ROUNDS) * 108);
        position[1] = FX(36 + (i % 5) * 28);
        if (answer <= LAST_RIGHT_ANSWER) {
            cell = NNS_G2dGetCellDataByIdx(q->cellBanks[SPRITES_LOWER], CELL_CIRCLE);
        } else {
            cell = NNS_G2dGetCellDataByIdx(q->cellBanks[SPRITES_LOWER], CELL_CROSS);
            position[0] += FX(1);
            position[1] += FX(1);
        }
        total += Ov020_AddCellSprites(manager, out, cell, position, 0, -1);
    }
    return total;
}

/* Loads the picture and the colours of a sprite set into the memory of a screen. */
void Ov020_LoadSpriteGraphics(int set, int vram, int pictureOffset, int coloursOffset) {
    void *picture;
    void *colours;
    void *pictureFile;
    void *coloursFile;

    pictureFile = SpriteFile_LoadPicture(&picture, gOv020_SpriteNcgrFiles[set].file);
    NNS_G2dLoadImage1DMapping(picture, pictureOffset, vram, gOv020_ImageProxy);
    Task_Invoke(pictureFile);
    coloursFile = SpriteFile_LoadPalette(&colours, gOv020_SpriteNclrFiles[set].file);
    NNS_G2dLoadPalette(colours, coloursOffset, vram, gOv020_PaletteProxy);
    Task_Invoke(coloursFile);
}

/* Loads the animations and the cells of a sprite set. The files have to stay in memory, and the
 * banks point into them. */
void Ov020_LoadSpriteBanks(int set, void **animationFile, void **cellFile,
    AnimationBank **animationBank, CellBank **cellBank) {
    *animationFile = (void *)SpriteFile_LoadAnimations(animationBank, gOv020_SpriteNanrFiles[set].file);
    *cellFile = (void *)SpriteFile_LoadCells(cellBank, gOv020_SpriteNcerFiles[set].file);
}

void Ov020_FreeSpriteBanks(void **animationFile, void **cellFile) {
    if (*animationFile != 0) {
        Task_Invoke(*animationFile);
        *animationFile = 0;
    }
    if (*cellFile != 0) {
        Task_Invoke(*cellFile);
        *cellFile = 0;
    }
}

/* The functions that begin with Add put sprites on the list of a screen and return how many. */

/* Covers the time bar from the right as the time runs out, in 16 pieces. */
int Ov020_AddTimeBar(SpriteManager *manager, Sprite **out) {
    Quiz *q = &gOv020_Quiz;
    int count;
    int i;
    int total;
    int position[2];
    int cell;

    if (gOv020_Quiz.timeLimit == 0) {
        count = 16;
    } else {
        count = ((q->timeLimit - q->timeLeft) << 4) / q->timeLimit;
    }
    position[0] = FX(198);
    position[1] = FX(4);
    total = 0;
    for (i = 0; i < count; i++) {
        if (i == 0) {
            cell = CELL_TIME_FIRST;
        } else if (i == 15) {
            cell = CELL_TIME_LAST;
        } else {
            cell = CELL_TIME_MIDDLE;
        }
        total += Ov020_AddCellSprites(manager, out,
            NNS_G2dGetCellDataByIdx(q->cellBanks[SPRITES_LOWER], (u16)cell), position, 0, -1);
        position[0] -= FX(10);
    }
    return total;
}

/* A circle in front of an answer. */
int Ov020_AddRightMark(int place, SpriteManager *manager, Sprite **out) {
    int position[2];

    position[0] = FX(11);
    position[1] = FX(place * ANSWER_SPACING + 35);
    return Ov020_AddCellSprites(manager, out,
        NNS_G2dGetCellDataByIdx(gOv020_Quiz.cellBanks[SPRITES_LOWER], CELL_CIRCLE),
        position, 0, -1);
}

/* A cross in front of an answer. */
int Ov020_AddWrongMark(int place, SpriteManager *manager, Sprite **out) {
    int position[2];

    position[0] = FX(12);
    position[1] = FX(place * ANSWER_SPACING + 36);
    return Ov020_AddCellSprites(manager, out,
        NNS_G2dGetCellDataByIdx(gOv020_Quiz.cellBanks[SPRITES_LOWER], CELL_CROSS), position, 0, -1);
}

/* The button that turns the page of a long question. */
int Ov020_AddPageButton(SpriteManager *manager, Sprite **out) {
    int position[2];
    Quiz *q = &gOv020_Quiz;
    u16 cell = gOv020_Quiz.pageButtonDown == 1 ? CELL_PAGE_BUTTON_DOWN : CELL_PAGE_BUTTON;

    position[0] = FX(216);
    position[1] = 0;
    return Ov020_AddCellSprites(manager, out,
        NNS_G2dGetCellDataByIdx(q->cellBanks[SPRITES_LOWER], cell), position, 0, -1);
}

/* A yellow bar behind a right answer. */
int Ov020_AddRightBar(int place, SpriteManager *manager, Sprite **out) {
    int position[2];

    position[0] = FX(36);
    position[1] = FX(place * ANSWER_SPACING + 30);
    return Ov020_AddCellSprites(manager, out,
        NNS_G2dGetCellDataByIdx(gOv020_Quiz.cellBanks[SPRITES_LOWER], CELL_YELLOW_BAR),
        position, 3, -1);
}

/* A blue bar behind a wrong answer. */
int Ov020_AddWrongBar(int place, SpriteManager *manager, Sprite **out) {
    int position[2];

    position[0] = FX(36);
    position[1] = FX(place * ANSWER_SPACING + 30);
    return Ov020_AddCellSprites(manager, out,
        NNS_G2dGetCellDataByIdx(gOv020_Quiz.cellBanks[SPRITES_LOWER], CELL_BLUE_BAR),
        position, 3, -1);
}

/* A frame around the chosen answer. */
int Ov020_AddSelectionFrame(int place, SpriteManager *manager, Sprite **out) {
    int position[2];

    position[0] = FX(3);
    position[1] = FX(place * ANSWER_SPACING + 26);
    return Ov020_AddCellSprites(manager, out,
        NNS_G2dGetCellDataByIdx(gOv020_Quiz.cellBanks[SPRITES_LOWER], CELL_FRAME),
        position, -1, -1);
}

/* The moving arrow below a question that has more pages. */
int Ov020_AddMoreArrow(SpriteManager *manager, Sprite **out) {
    int position[2];
    CellAnimation *arrow = &gOv020_Quiz.animations[SPRITES_UPPER];
    int cell = arrow->cell;

    position[0] = FX(arrow->x + 119);
    position[1] = FX(arrow->y + 174);
    return Ov020_AddCellSprites(manager, out, cell, position, 0, -1);
}

/* First step: sets up both screens and chooses the questions and their answers. */
int Ov020_InitQuiz(void) {
    typedef struct {
        u16 texts[4];
    } Order;
    Order shuffled;
    Order initial;
    int k, j, i, easyRounds, a, b;
    u16 *list, *cur;
    u16 swap;
    Quiz *q = &gOv020_Quiz;

    REG_DISPCNT = REG_DISPCNT & ~PLANES_MASK;
    REG_DB_DISPCNT = REG_DB_DISPCNT & ~PLANES_MASK;
    Fill32(0, q, sizeof(Quiz));
    NNS_FndInitAllocatorForExpHeap(&gOv020_Allocator, data_02104e3c.heap, 4);
    NNS_G2dInitImageProxy(gOv020_ImageProxy);
    NNS_G2dInitImagePaletteProxy(gOv020_PaletteProxy);
    Screen_Reset();

    /* Clear the video memory, both lists of sprites and the palettes. */
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, (void *)0x06800000, 0xa4000);
    func_0208cba8();
    NNS_G2dInitAnimCtrl(&gOv020_Quiz.unusedControl);
    MIi_CpuClearFast(ATTR0_HIDDEN, (void *)0x07000000, 0x400);
    MIi_CpuClearFast(ATTR0_HIDDEN, (void *)0x07000400, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000000, 0x400);
    MIi_CpuClearFast(0, (void *)0x05000400, 0x400);
    GX_SetBankForBG(VRAM_A);
    GX_SetBankForOBJ(VRAM_B);
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForBGExtPltt(VRAM_G);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    {
        /* The main engine shows the lower screen. */
        u16 power = REG_POWCNT1;
        power = power & ~0x8000;
        REG_POWCNT1 = power;
    }
    GX_SetGraphicsMode(1, 0, 0);
    {
        volatile u16 *bg = &REG_BG0CNT;
        bg[0] = (bg[0] & BGCNT_KEEP) | (BG_TILES(0) | BG_MAP(30) | BG_256_COLOURS | BG_SLOT_PLUS_2);
        bg[1] = (bg[1] & BGCNT_KEEP) | (BG_TILES(1) | BG_MAP(29) | BG_SLOT_PLUS_2);
        bg[2] = (bg[2] & BGCNT_KEEP) | (BG_TILES(3) | BG_MAP(28));
        bg[3] = (bg[3] & BGCNT_KEEP) | (BG_TILES(4) | BG_MAP(31));
        REG_DB_BG0CNT = (REG_DB_BG0CNT & BGCNT_KEEP) | (BG_TILES(4) | BG_MAP(31));
        REG_DB_BG3CNT = (REG_DB_BG3CNT & BGCNT_KEEP) | (BG_TILES(0) | BG_MAP(30) | BG_256_COLOURS);
    }

    /* Texts: white, and grey for the wrong answers. */
    Text_LoadHalfWidthFonts(12);
    Palette_MakeGradient(BG_PALETTE(TEXT_PALETTE), 0x7fff, 0x421);
    Palette_MakeGradient(BG_PALETTE(DIMMED_PALETTE), 0x3def, 0x421);
    Palette_MakeGradient(DB_BG_PALETTE(TEXT_PALETTE), 0x7fff, 0x421);
    CardData_SetWork(gOv020_Quiz.gameText);
    gOv020_Quiz.gameText[0] = gSave.language;
    CardData_Load(gOv020_Quiz.gameText[0]);
    SpriteList_Create(1);
    SpriteList_Create(2);

    REG_DISPCNT = (REG_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    NNS_G2dInitOamManagerModule();
    func_0207f050(&gOv020_Quiz.screens[0].manager, 0, 128, 0);
    func_0207f050(&gOv020_Quiz.screens[1].manager, 0, 128, 1);
    gOv020_Quiz.phase = PHASE_FADE_IN;

    /* With the right spirit some rounds have three answers instead of four. */
    easyRounds = 0;
    if (ACTIVE_SPIRIT(gSave) == SPIRIT_EASIER) {
        if (gSave.spirits[SPIRIT_EASIER].level != 1) {
            if (gSave.spirits[SPIRIT_EASIER].level != 2) {
                easyRounds = 3;
            } else {
                easyRounds = 10;
            }
        } else {
            easyRounds = 5;
        }
    }
    for (i = 0; i < easyRounds; i++) {
        q->answerCounts[i] = 3;
    }
    for (; i < ROUNDS; i++) {
        q->answerCounts[i] = 4;
    }
    for (i = 0; i < 100; i++) {
        a = func_020a9828() % ROUNDS;
        b = func_020a9828() % ROUNDS;
        swap = q->answerCounts[a];
        q->answerCounts[a] = q->answerCounts[b];
        q->answerCounts[b] = swap;
    }

    Ov020_LoadQuizIndex(&q->textIndex);
    {
        /* List the questions never seen, then if needed those never answered right, then if
         * needed the rest. Shuffle each group, take the first ten and shuffle those. */
        int counts[3] = {0, 0, 0};
        list = Task_PostLocked(QUESTION_NUMBERS * 2, 4, 0);
        cur = list;
        for (i = 1; i < QUESTION_NUMBERS; i++) {
            u32 mask = 1u << (i & 31);
            if (i >= FIRST_UNUSED_QUESTION && i <= LAST_UNUSED_QUESTION) {
                gSave.questionsSeen[i >> 5] &= ~mask;
                gSave.questionsSolved[i >> 5] &= ~mask;
            } else if (!(gSave.questionsSeen[i >> 5] & mask)) {
                *cur++ = i;
                counts[0]++;
            }
        }
        if (counts[0] < ROUNDS) {
            for (i = 1; i < QUESTION_NUMBERS; i++) {
                if ((gSave.questionsSeen[i >> 5] & (1u << (i & 31)))
                    && !(gSave.questionsSolved[i >> 5] & (1u << (i & 31)))) {
                    *cur++ = i;
                    counts[1]++;
                }
            }
        }
        if (counts[0] + counts[1] < ROUNDS) {
            for (i = 1; i < QUESTION_NUMBERS; i++) {
                if ((gSave.questionsSeen[i >> 5] & (1u << (i & 31)))
                    && (gSave.questionsSolved[i >> 5] & (1u << (i & 31)))) {
                    *cur++ = i;
                    counts[2]++;
                }
            }
        }
        cur = list;
        for (j = 0; j < 3; j++) {
            if (counts[j] != 0) {
                int t;
                for (t = 0; t < QUESTION_NUMBERS * 2; t++) {
                    u16 *first = cur + func_020a9828() % counts[j];
                    u16 *second = cur + func_020a9828() % counts[j];
                    swap = *first;
                    *first = *second;
                    *second = swap;
                }
                cur += counts[j];
            }
        }
        MIi_CpuCopy16(list, q->questions, sizeof(q->questions));
        for (i = 0; i < 100; i++) {
            u16 from = func_020a9828() % ROUNDS;
            u16 to = func_020a9828() % ROUNDS;
            swap = q->questions[from];
            q->questions[from] = q->questions[to];
            q->questions[to] = swap;
        }
    }

    /* Choose the answers: a right one first, then three wrong ones. The places on the screen are
     * shuffled when the round begins. */
    initial = *(const Order *)gOv020_WrongAnswerTexts;
    for (k = 0; k < ROUNDS; k++) {
        if (Ov020_ReadQuizText(q->questions[k], PART_SECOND_RIGHT_ANSWER, 0)) {
            q->answers[k][0] = func_020a9828() & 1;
        } else {
            q->answers[k][0] = 0;
        }
        if (Ov020_ReadQuizText(q->questions[k], PART_FOURTH_WRONG_ANSWER, 0)) {
            int m;
            shuffled = initial;
            for (m = 0; m < 100; m++) {
                u16 from = func_020a9828() & 3;
                u16 to = func_020a9828() & 3;
                swap = shuffled.texts[from];
                shuffled.texts[from] = shuffled.texts[to];
                shuffled.texts[to] = swap;
            }
            q->answers[k][1] = shuffled.texts[0];
            q->answers[k][2] = shuffled.texts[1];
            q->answers[k][3] = shuffled.texts[2];
        } else {
            q->answers[k][1] = 2;
            q->answers[k][2] = 3;
            q->answers[k][3] = 4;
        }
    }
    Task_InvokeLocked(list);
    return 1;
}

/* Second step: loads the sprites and backgrounds, with both screens black. */
int Ov020_LoadQuizGraphics(void) {
    int i, j;
    CellAnimation *animation;
    int count;
    Quiz *q = &gOv020_Quiz;
    CellBank **cellBank;
    AnimationBank **animationBank;
    void **cellFile, **animationFile;

    Ov020_LoadSpriteGraphics(SPRITES_LOWER, VRAM_2D_MAIN, 0, 0);
    Ov020_LoadSpriteGraphics(SPRITES_UPPER, VRAM_2D_SUB, 0, 0);
    cellBank = gOv020_Quiz.cellBanks;
    animationBank = gOv020_Quiz.animationBanks;
    cellFile = gOv020_Quiz.cellFiles;
    animationFile = gOv020_Quiz.animationFiles;
    for (i = 0; i < 2; i++, cellBank++, animationBank++, cellFile++, animationFile++) {
        Ov020_LoadSpriteBanks(i, animationFile, cellFile, animationBank, cellBank);
    }
    for (i = 0; i < 2; i++) {
        count = gOv020_AnimationCounts[i];
        j = 0;
        if (j < count) {
            animation = &q->animations[i];
            do {
                NNS_G2dInitCellAnimation(animation,
                    NNS_G2dGetAnimSequenceByIdx(q->animationBanks[i], (u16)j), q->cellBanks[i]);
                NNS_G2dSetCellAnimationSpeed(animation, FX(1));
                animation->control.active = 1;
                animation++;
                j++;
            } while (j < count);
        }
    }
    Ov020_LoadCursorBg();
    Ov020_LoadAnswerBg0(4);
    Ov020_LoadAnswerBg3(4);
    Ov020_LoadUpperBg();
    gOv020_Quiz.phaseLength = FRAMES(30);
    gOv020_Quiz.phaseTimer = FRAMES(30);
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    return 1;
}

/* Third step: one frame of the fade from black. */
int Ov020_FadeInQuiz(void) {
    int i;
    Quiz *q = &gOv020_Quiz;
    int done = 0;
    Screen *screen = gOv020_Quiz.screens;
    Sprite *out[2];
    int counts[2] = {0, 0};
    int brightness;

    for (i = 0; i < 2; screen++, i++) {
        NNS_G2dApplyOamManagerToHW(&screen->manager);
        NNS_G2dResetOamManagerBuffer(&screen->manager);
    }
    out[0] = q->screens[0].sprites;
    out[1] = q->screens[1].sprites;
    counts[0] += Ov020_AddTimeBar(&q->screens[0].manager, out);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&q->screens[i].manager, q->screens[i].sprites, (u16)counts[i]);
        }
    }

    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK)
        | PLANES(PLANE_BG0 | PLANE_BG1 | PLANE_BG3 | PLANE_OBJ);
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 1;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG2CNT = REG_BG2CNT & ~BGCNT_PRIORITY;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(PLANE_BG0 | PLANE_BG3 | PLANE_OBJ);
    REG_DB_BG0CNT = REG_DB_BG0CNT & ~BGCNT_PRIORITY;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 1;
    REG_DB_BG2CNT = (REG_DB_BG2CNT & ~BGCNT_PRIORITY) | 2;
    REG_DB_BG3CNT = (REG_DB_BG3CNT & ~BGCNT_PRIORITY) | 3;
    GX_DispOn();
    REG_DB_DISPCNT |= 0x10000;                  /* sub engine on */

    q->phaseTimer -= ONE_FRAME;
    if (q->phaseTimer < 0) {
        q->phaseTimer = 0;
    }
    brightness = -(q->phaseTimer << 4) / q->phaseLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (q->phaseTimer == 0) {
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
        q->phase = PHASE_CLEAR;
        Sound_PlayMusic(0x1b, 1, 0, -1);
        done = 1;
    }
    return done;
}

static inline int getPlanes(void) {
    return (REG_DISPCNT & PLANES_MASK) >> 8;
}

static inline void setPlanes(int planes) {
    REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | (planes << 8);
}

static inline void setPhaseLength(int time) {
    gOv020_Quiz.phaseLength = time;
    gOv020_Quiz.phaseTimer = time;
}

/* Fourth step: one frame of the ten rounds and the result. First the input, then what the phase
 * does in every frame, the sprites, and last the change to the next phase. */
int Ov020_RunQuizRounds(void) {
    Quiz *q = &gOv020_Quiz;
    int touchHandled = 0;
    int done = 0;
    Sprite *out[2];
    int counts[2] = {0, 0};
    int i;
    Screen *screen = gOv020_Quiz.screens;

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&screen->manager);
        NNS_G2dResetOamManagerBuffer(&screen->manager);
        screen++;
    }

    /* The page button works in every phase. */
    q->turnPage = 0;
    if (Touch_IsPressed()) {
        if (q->hasPages == 1 && q->answerTouched == 0 && Ov020_IsTouchInRect(216, 0, 35, 25) == 1) {
            q->pageButtonTouched = 1;
            q->pageButtonDown = 1;
            q->turnPage = 1;
            touchHandled = 1;
        }
    } else if (Touch_IsHeldRaw()) {
        if (q->pageButtonTouched == 1) {
            q->pageButtonDown = Ov020_IsTouchInRect(216, 0, 35, 25) == 1 ? 1 : 0;
        }
    } else if (Touch_IsReleased()) {
        if (q->pageButtonTouched == 1) {
            q->pageButtonTouched = 0;
            q->pageButtonDown = 0;
        }
        touchHandled = 1;
    }

    /* The cursor follows the touch; letting go chooses the answer. */
    if (q->phase == PHASE_CHOOSE) {
        if (Touch_IsPressed()) {
            if (q->pageButtonTouched == 0 && q->answerTouched == 0) {
                int answer = Ov020_GetTouchedAnswer();
                if (answer != -1) {
                    q->previousCursor = q->cursor;
                    q->cursor = answer;
                    q->moveLength = FRAMES(10);
                    q->moveTimer = FRAMES(10);
                    q->answerTouched = 1;
                    touchHandled = 1;
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                }
            }
        } else if (Touch_IsHeldRaw()) {
            touchHandled = 1;
            if (q->answerTouched == 1) {
                int answer = Ov020_GetTouchedAnswer();
                if (answer != -1 && answer != q->cursor) {
                    q->previousCursor = q->cursor;
                    q->cursor = answer;
                    q->moveLength = FRAMES(10);
                    q->moveTimer = FRAMES(10);
                    q->answerTouched = 1;
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                }
            }
        } else if (Touch_IsReleased()) {
            if (q->answerTouched == 1) {
                q->answerTouched = 0;
                q->phaseDone = 1;
            }
            touchHandled = 1;
        }
    }

    if (!touchHandled) {
        if (q->phase == PHASE_CHOOSE) {
            if (gKeys.pressed & KEY_A) {
                q->answerTouched = 0;
                q->phaseDone = 1;
            } else if (q->moveTimer == 0) {
                int last = q->answerCounts[q->round - 1] - 1;
                if ((gKeys.held & KEY_DOWN) && q->cursor < last) {
                    q->previousCursor = q->cursor;
                    q->cursor++;
                    q->moveLength = FRAMES(10);
                    q->moveTimer = FRAMES(10);
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                } else if ((gKeys.held & KEY_UP) && q->cursor > 0) {
                    q->previousCursor = q->cursor;
                    q->cursor--;
                    q->moveLength = FRAMES(10);
                    q->moveTimer = FRAMES(10);
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 1);
                }
            }
        }
        if (q->pageButtonTouched == 0 && q->hasPages == 1 && (gKeys.pressed & KEY_Y)) {
            q->turnPage = 1;
        }
    }
    if (q->turnPage == 1) {
        Ov020_HideQuestion();
        q->questionPage = Ov020_ShowQuestionPage(q->questionPage + 1);
        Sound_PlayEffect(SOUND_CARD_OPEN, -1, 0, 1);
    }

    out[0] = q->screens[0].sprites;
    out[1] = q->screens[1].sprites;
    switch (q->phase) {
    case PHASE_CLEAR:
        Ov020_HideTitle();
        Ov020_ClearTitle();
        Ov020_HideQuestion();
        Ov020_ClearQuestion();
        for (i = 0; i < q->answerCounts[q->round - 1]; i++) {
            Ov020_HideAnswer(q->answerCounts[q->round - 1], i);
            Ov020_ClearAnswer(q->answerCounts[q->round - 1], i);
        }
        q->questionPage = 0;
        q->hasPages = 0;
        q->cursorVisible = 0;
        q->cursor = 0;
        q->moveTimer = 0;
        q->moveLength = 1;
        q->timeIsShort = 0;
        q->phaseDone = 1;
        break;
    case PHASE_TITLE:
        if (q->phaseTimer == q->phaseLength) {
            Ov020_DrawTitle();
            Ov020_ShowTitle();
        }
        q->phaseTimer -= ONE_FRAME;
        if (q->phaseTimer <= 0) {
            q->phaseDone = 1;
            Sound_PlayEffect(SOUND_QUESTION1, -1, 0, 1);
        }
        break;
    case PHASE_FILL_TIME:
        q->timeLeft += ONE_FRAME;
        if (q->timeLeft >= q->timeLimit) {
            q->timeLeft = q->timeLimit;
            q->phaseTimer -= ONE_FRAME;
            if (q->phaseTimer <= 0) {
                Sound_PlayEffect(SOUND_QUESTION2, -1, 0, 1);
                q->phaseDone = 1;
            }
        }
        break;
    case PHASE_QUESTION:
        if (q->phaseTimer == q->phaseLength) {
            Ov020_DrawQuestion(q->questions[q->round - 1]);
            Ov020_ShowQuestionPage(q->questionPage);
            q->hasPages = q->questionRows > PAGE_ROWS ? 1 : 0;
        }
        q->phaseTimer -= ONE_FRAME;
        if (q->phaseTimer <= 0) {
            q->phaseDone = 1;
            if (q->answerCounts[q->round - 1] == 3) {
                Ov020_LoadAnswerBg0(3);
                Ov020_LoadAnswerBg3(3);
            }
        }
        break;
    case PHASE_ANSWERS: {
        int question = q->questions[q->round - 1];
        for (i = 0; i < q->answerCounts[q->round - 1]; i++) {
            Ov020_DrawAnswer(i, question, q->answers[q->round - 1][i]);
            Ov020_ShowAnswer(q->answerCounts[q->round - 1], i);
        }
        q->phaseDone = 1;
        break;
    }
    case PHASE_CHOOSE: {
        /* Below five sixteenths of the time there is a sound at each sixteenth. */
        int previous = (q->timeLeft << 4) / q->timeLimit;
        int current;
        q->timeLeft -= ONE_FRAME;
        current = (q->timeLeft << 4) / q->timeLimit;
        if (current < 5) {
            q->timeIsShort = 1;
        }
        if (previous != current && q->timeIsShort == 1) {
            Sound_PlayEffect(SOUND_HURRY, -1, 0, 1);
        }
        if (q->timeLeft < 0) {
            q->phaseDone = 1;
        }
        break;
    }
    case PHASE_CHOSEN:
        if (q->moveTimer > 0) {
            Ov020_UpdateCursor(q->cursor);
        } else {
            int chosen = q->chosen[q->round - 1];
            q->cursorVisible = 0;
            if (chosen != NO_ANSWER) {
                /* The frame blinks for the first half. */
                if (q->phaseTimer < (q->phaseLength >> 1) || !(q->phaseTimer & FRAMES(2))) {
                    counts[0] += Ov020_AddSelectionFrame(chosen, &q->screens[0].manager, &out[0]);
                }
            } else {
                q->phaseTimer = 0;
            }
            q->phaseTimer -= ONE_FRAME;
            if (q->phaseTimer < 0) {
                q->phaseDone = 1;
            }
        }
        break;
    case PHASE_SOLUTION:
        if (q->phaseTimer == q->phaseLength) {
            for (i = 0; i < q->answerCounts[q->round - 1]; i++) {
                if (q->answers[q->round - 1][i] > LAST_RIGHT_ANSWER) {
                    Ov020_ShowAnswerDimmed(q->answerCounts[q->round - 1], i);
                    if (i == q->chosen[q->round - 1]) {
                        Sound_PlayEffect(SOUND_QUIZ_NO, -1, 0, 1);
                    }
                } else if (i == q->chosen[q->round - 1]) {
                    Sound_PlayEffect(SOUND_QUIZ_YES, -1, 0, 1);
                }
            }
            if (q->chosen[q->round - 1] == NO_ANSWER) {
                Sound_PlayEffect(SOUND_QUIZ_NO, -1, 0, 1);
            }
        }
        for (i = 0; i < q->answerCounts[q->round - 1]; i++) {
            if (q->answers[q->round - 1][i] <= LAST_RIGHT_ANSWER) {
                counts[0] += Ov020_AddRightBar(i, &q->screens[0].manager, &out[0]);
                counts[0] += Ov020_AddRightMark(i, &q->screens[0].manager, &out[0]);
            } else {
                counts[0] += Ov020_AddWrongBar(i, &q->screens[0].manager, &out[0]);
                if (i == q->chosen[q->round - 1]) {
                    counts[0] += Ov020_AddWrongMark(i, &q->screens[0].manager, &out[0]);
                }
            }
        }
        if (q->chosen[q->round - 1] != NO_ANSWER) {
            counts[0] += Ov020_AddSelectionFrame(q->chosen[q->round - 1],
                &q->screens[0].manager, &out[0]);
        }
        q->phaseTimer -= ONE_FRAME;
        if (q->phaseTimer < 0) {
            q->timeLeft = 0;
            Ov020_LoadAnswerBg0(4);
            Ov020_LoadAnswerBg3(4);
            q->phaseDone = 1;
        }
        break;
    case PHASE_RESULT:
        if (q->phaseTimer == q->phaseLength) {
            Save *save;
            Ov020_HideTitle();
            Ov020_ClearTitle();
            Ov020_HideQuestion();
            Ov020_ClearQuestion();
            for (i = 0; i < q->answerCounts[q->round - 1]; i++) {
                Ov020_HideAnswer(q->answerCounts[q->round - 1], i);
                Ov020_ClearAnswer(q->answerCounts[q->round - 1], i);
            }
            q->questionPage = 0;
            q->hasPages = 0;
            q->cursorVisible = 0;
            q->cursor = 0;
            q->moveTimer = 0;
            q->moveLength = 1;
            Ov020_DrawResultNumber(-1);
            save = &gSave;
            for (i = 0; i < ROUNDS; i++) {
                int question = q->questions[i];
                save->questionsSeen[question >> 5] |= 1 << (question & 31);
                /* chosen can be NO_ANSWER here, which reads far beyond the table. */
                if (q->answers[i][q->chosen[i]] <= LAST_RIGHT_ANSWER) {
                    save->questionsSolved[question >> 5] |= 1 << (question & 31);
                }
            }
            q->round++;
            Ov020_DrawTitle();
            Ov020_ShowTitle();
            Ov020_DrawResultNumber(0);
            q->phaseTimer -= ONE_FRAME;
        } else {
            /* One more round appears at each twentieth of the phase: all ten by the middle. */
            int timer, before, now;
            before = q->phaseTimer * 20 / q->phaseLength - 10;
            timer = q->phaseTimer -= ONE_FRAME;
            now = timer * 20 / q->phaseLength - 10;
            if (timer < 0) {
                counts[1] += Ov020_AddResultMarks(ROUNDS - 1, &q->screens[1].manager, &out[1]);
                q->phaseDone = 1;
            } else {
                int last = 9 - before;
                int current = 9 - now;
                if (last >= ROUNDS) {
                    last = ROUNDS - 1;
                }
                if (current >= ROUNDS) {
                    current = ROUNDS - 1;
                }
                if (current != last) {
                    for (i = last + 1; i <= current; i++) {
                        Ov020_DrawResultNumber(i);
                    }
                }
                counts[1] += Ov020_AddResultMarks(current, &q->screens[1].manager, &out[1]);
            }
        }
        break;
    }

    counts[0] += Ov020_AddTimeBar(&q->screens[0].manager, &out[0]);
    if (q->cursorVisible == 1) {
        setPlanes(getPlanes() | PLANE_BG2);
        Ov020_UpdateCursor(q->cursor);
    } else {
        setPlanes(getPlanes() & ~PLANE_BG2);
    }
    if (q->hasPages == 1) {
        counts[0] += Ov020_AddPageButton(&q->screens[0].manager, &out[0]);
        counts[1] += Ov020_AddMoreArrow(&q->screens[1].manager, &out[1]);
    }
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&q->screens[i].manager, q->screens[i].sprites, (u16)counts[i]);
        }
    }
    {
        CellAnimation *animation;
        int count, k, j;
        for (k = 0; k < 2; k++) {
            count = gOv020_AnimationCounts[k];
            j = 0;
            if (j < count) {
                animation = &q->animations[k];
                do {
                    NNS_G2dTickCellAnimation(animation, ONE_FRAME);
                    j++;
                    animation++;
                } while (j < count);
            }
        }
    }

    if (q->phaseDone == 1) {
        q->phaseDone = 0;
        switch (q->phase) {
        case PHASE_CLEAR:
            q->round++;
            setPhaseLength(FRAMES(40));
            q->phase = PHASE_TITLE;
            break;
        case PHASE_TITLE:
            q->timeLimit = FRAMES(30);
            q->timeLeft = 0;
            setPhaseLength(FRAMES(30));
            q->phase = PHASE_FILL_TIME;
            break;
        case PHASE_FILL_TIME:
            setPhaseLength(FRAMES(60));
            q->phase = PHASE_QUESTION;
            break;
        case PHASE_QUESTION:
            if (q->answerCounts[q->round - 1] != 0) {
                int round = q->round - 1;
                for (i = 0; i < 100; i++) {
                    int a = func_020a9828() % q->answerCounts[q->round - 1];
                    int b = func_020a9828() % q->answerCounts[q->round - 1];
                    u16 swap = q->answers[round][a];
                    q->answers[round][a] = q->answers[round][b];
                    q->answers[round][b] = swap;
                }
            }
            q->phase = PHASE_ANSWERS;
            break;
        case PHASE_ANSWERS: {
            int extra;
            q->cursorVisible = 1;
            if (ACTIVE_SPIRIT(gSave) != SPIRIT_MORE_TIME) {
                extra = 0;
            } else {
                u16 level = gSave.spirits[SPIRIT_MORE_TIME].level;
                if (level != 1) {
                    extra = level != 2 ? 180 : 720;
                } else {
                    extra = 360;
                }
            }
            gOv020_Quiz.timeLimit = FRAMES(extra + 720);
            gOv020_Quiz.timeLeft = FRAMES(extra + 720);
            q->huePeriod = FRAMES(30);
            q->hueTimer = FRAMES(30);
            q->phase = PHASE_CHOOSE;
            break;
        }
        case PHASE_CHOOSE:
            if (q->timeLeft < 0) {
                q->chosen[q->round - 1] = NO_ANSWER;
                q->cursorVisible = 0;
            } else {
                q->chosen[q->round - 1] = q->cursor;
                Sound_PlayEffect(SOUND_DECIDE, -1, 0, 1);
            }
            setPhaseLength(FRAMES(90));
            q->phase = PHASE_CHOSEN;
            break;
        case PHASE_CHOSEN:
            setPhaseLength(FRAMES(180));
            q->phase = PHASE_SOLUTION;
            break;
        case PHASE_SOLUTION:
            if (q->round != ROUNDS) {
                q->phase = PHASE_CLEAR;
            } else {
                setPhaseLength(FRAMES(600));
                q->phase = PHASE_RESULT;
            }
            break;
        case PHASE_RESULT:
            q->phase = PHASE_FADE_OUT;
            setPhaseLength(FRAMES(60));
            Sound_FadeOut(0x08f00000, 60);
            Sound_FadeOut(0x08f00003, 60);
            done = 1;
            break;
        }
    }
    return done;
}

/* Fifth step: one frame of the fade to black. */
int Ov020_FadeOutQuiz(void) {
    Quiz *q = &gOv020_Quiz;
    int done = 0;
    Sprite *out[2];
    int counts[2] = {0, 0};
    int i;
    Screen *screen = gOv020_Quiz.screens;
    int brightness;

    for (i = 0; i < 2; i++) {
        NNS_G2dApplyOamManagerToHW(&screen->manager);
        NNS_G2dResetOamManagerBuffer(&screen->manager);
        screen++;
    }
    out[0] = q->screens[0].sprites;
    out[1] = q->screens[1].sprites;
    counts[0] += Ov020_AddTimeBar(&q->screens[0].manager, out);
    counts[1] += Ov020_AddResultMarks(ROUNDS - 1, &q->screens[1].manager, &out[1]);
    for (i = 0; i < 2; i++) {
        if (counts[i] > 0) {
            NNS_G2dEntryOamManagerOam(&q->screens[i].manager, q->screens[i].sprites, (u16)counts[i]);
        }
    }

    q->phaseTimer -= ONE_FRAME;
    if (q->phaseTimer < 0) {
        q->phaseTimer = 0;
    }
    brightness = -16 - -(q->phaseTimer << 4) / q->phaseLength;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, brightness);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, brightness);
    if (!q->phaseTimer) {
        setPlanes(0);
        GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
        REG_DB_DISPCNT &= ~PLANES_MASK;
        GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
        done = 1;
    }
    return done;
}

/* Last step: frees the files, counts the right answers and gives the titles that they earn. */
int Ov020_FinishQuiz(void) {
    Quiz *q = &gOv020_Quiz;
    int i;
    void **cellFile = gOv020_Quiz.cellFiles;
    void **animationFile = gOv020_Quiz.animationFiles;

    for (i = 0; i < 2; i++) {
        Ov020_FreeSpriteBanks(animationFile, cellFile);
        cellFile++;
        animationFile++;
    }

    gSharedState.result = 0;
    for (i = 0; i < ROUNDS; i++) {
        /* chosen can be NO_ANSWER here, which reads far beyond the table. */
        if (q->answers[i][q->chosen[i]] <= LAST_RIGHT_ANSWER) {
            gSharedState.result++;
        }
    }
    if (gSharedState.result == ROUNDS) {
        Save *save = &gSave;
        PlayerTitle_Unlock(TITLE_STUDY_KING);
        if (gSave.perfectQuizzes < 0x7fff) {
            save->perfectQuizzes++;
        }
        if (save->perfectQuizzes >= 10) {
            PlayerTitle_Unlock(TITLE_ELITE_DUELIST);
        }
    }

    if (q->textIndex != 0) {
        Task_Invoke(q->textIndex);
        q->textIndex = 0;
    }
    return 1;
}
