#ifndef GAME_OV002_DIALOG_H_
#define GAME_OV002_DIALOG_H_

#include "game/ov002_choice_ids.h"
#include "ov002_screen.h"
#include "game/types.h"
#include "ov002_rewards.h"

enum {
    DIALOG_TEXT_LAYER = 1 << 2,
    DIALOG_FRAME_LAYER = 1 << 3,
    DIALOG_LAYERS = DIALOG_TEXT_LAYER | DIALOG_FRAME_LAYER,
    DIALOG_PRESS_TICKS = 16,
    DIALOG_INPUT_DELAY = 16,
    DIALOG_TEXT_FADE = 8,
    DIALOG_VISIBLE_CARDS = 6,
    DIALOG_PHASE_BUTTON = 15,
    DIALOG_PREVIOUS = 16,
    DIALOG_NEXT = 17
};

typedef struct {
    int active, highlight, label;
    int x, y, tiles;
    int pressTicks, value;
} Ov002DialogButton;            /* 0x20 */

typedef struct {
    const char *name;
    int palette;
} Ov002ButtonKind;

extern const Ov002ButtonKind gOv002_DialogButtonStyles[];

/* Starts at 0x1f8 in the dialogue. The C++ draw method supplies the first word. */
#ifdef __cplusplus
struct Control {
    virtual void draw();
    int x, y;
};
struct Slider : Control {
    virtual void draw();
#else
typedef struct {
    void *vtable;
    int x, y;
#endif
    int hit, pressed, dragPart, thumbOffset, grabOffset, repeatTicks;
    u8 shown;
    char pad25[3];
    int width, border, thumbSize, trackLength;
    u8 horizontal;
    char pad39[3];
    int top, min, max, pageSize;
#ifdef __cplusplus
};
typedef Slider Ov002Slider;
#else
} Ov002Slider;
#endif

/* Sorting temporarily uses the high half of each display entry. */
typedef union {
    u32 word;
    struct { u16 value, key; };
} Ov002SortEntry;

typedef struct Ov002ListView {
    int active, mode;
    char pad8[0x18];
    int index, count, scroll;
    char pad2C[0x38];
    int sort;
    Ov002SortEntry *entries, *scratch, *cardIds;
    char pad74[0x184];
    Ov002Slider slider;
} Ov002ListView;

typedef struct Ov002Dialog {
#ifndef __cplusplus
    /* C++ constructs the slider directly. The other views belong to the C callers. */
    union {
        Ov002ListView list;
        Ov002Rewards rewards;
        struct {
#endif
            int active, mode;
            u32 bits;                   /* Depends on the prompt. */
            int mask;
            u32 choice;
            int selection, invalid, cancel;
            int index, count, scroll, previousScroll;
            int row, height, fade, showResultScroll;
            int cycleChoices, closing, opening, total;
            int scrollHoldFrames, delay;
            char pad58[8];
            int cursor, sort;           /* cursor 0 for cards, 1 for choices, 2..9 for sorting */
            int *entries;               /* 0x68, display order to list index */
            int unk6C;                  /* list.scratch in the sorting view */
            int *cardIds;                /* 0x70, declaration lists use IDs directly */
            u16 cursorPalette[16];     /* 0x74 */
            union {
                char work[0x100];       /* 0x94 */
                u16 ids[128];
                u16 ritualTiles[128];
                int frameRows[3][16];
            };
            int options;                /* 0x194 */
            Ov002DialogButton buttons[3];
            Ov002Slider slider;         /* 0x1f8 */
#ifndef __cplusplus
        };
    };
#endif
} Ov002Dialog;

extern Ov002Dialog gOv002_Dialog;

void Ov002_BuildCardListIndices(Ov002Dialog *dialog);
void Ov002_ConfirmDialogChoice(Ov002Dialog *dialog);
int Ov002_DoesDialogCaptureInput(Ov002Dialog *dialog);
void Ov002_DrawAttributeChoices(Ov002Dialog *self);
void Ov002_DrawDialog(Ov002Dialog *dialog);
void Ov002_DrawDialogButton(Ov002DialogButton *button);
void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
void Ov002_DrawDialogCursor(Ov002Dialog *dialog);
void Ov002_DrawDialogFrame(Ov002Dialog *dialog, int rows);
void Ov002_DrawDialogText(Ov002Dialog *self, u32 text);
void Ov002_DrawDieFaceChoices(Ov002Dialog *self);
void Ov002_DrawListCardDetails(Ov002Dialog *dialog);
void Ov002_DrawPhaseChoices(Ov002Dialog *self);
void Ov002_DrawReplyFrame(Ov002Dialog *self, int lines);
void Ov002_DrawTypeChoices(Ov002Dialog *dialog);
void Ov002_GetDialogButtonSize(Ov002DialogButton *button, s32 *width, s32 *height);
void Ov002_HandleDialogKeys(Ov002Dialog *dialog);
void Ov002_HandleDialogTouch(Ov002Dialog *dialog);
int Ov002_HitTestDialog(Ov002Dialog *dialog, int currentPoint);
int Ov002_HitTestDialogButton(Ov002DialogButton *button, int x, int y);
void Ov002_InitDialogButton(
        Ov002DialogButton *button, int x, int y, int label, int tiles, int value);
void Ov002_InitDialogGraphics(Ov002Dialog *dialog);
int Ov002_IsDialogBlocking(Ov002Dialog *dialog);
int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
int Ov002_IsDialogVisible(Ov002Dialog *dialog);
int Ov002_MeasureLongestReply(Ov002Dialog *self);
/* The text can be a message number or a text address. */
void Ov002_OpenDialog(Ov002Dialog *self, int mode, u32 text, u32 bits);
void Ov002_PressDialogButton(Ov002DialogButton *button);
void Ov002_RequestDialogClose(Ov002Dialog *dialog);
void Ov002_UpdateDialog(Ov002Dialog *dialog);
void Ov002_UpdateDialogButton(Ov002DialogButton *button);

#endif /* GAME_OV002_DIALOG_H_ */
