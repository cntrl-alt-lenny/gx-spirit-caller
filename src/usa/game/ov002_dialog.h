#ifndef GAME_OV002_DIALOG_H_
#define GAME_OV002_DIALOG_H_

#include "game/ov002_choice_ids.h"
#include "game/ov002_screen.h"
#include "game/types.h"
#include "game/ov002_rewards.h"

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
    int palette;
    const char *name;
} Ov002ButtonKind;

typedef struct {
    Ov002ButtonKind kinds[17];  /* by Ov002DialogButton.label */
    int last;                   /* what it is for is not known */
} Ov002ButtonKinds;

extern const Ov002ButtonKinds gOv002_DialogButtonKinds;

typedef struct {
    int unk0, unk4;
    int unk8, unkC, unk10;
    u8 shown;
    char pad15[3];
    int unk18, unk1C, unk20, unk24;
    u8 horizontal;
    char pad29[3];
    int top, min, max, pageSize;
} Ov002DialogScroll;

/* Starts at 0x1f8 in the dialogue. The C++ draw method supplies the first word. */
typedef struct {
    void *vtable;
    int x, y, hit, pressed, dragPart, thumbOffset, grabOffset, repeatTicks;
    u8 shown;
    char pad25[3];
    int width, border, thumbSize, trackLength;
    u8 horizontal;
    char pad39[3];
    int top, min, max, pageSize;
} Ov002Slider;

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
    union {
        Ov002ListView list;
        Ov002Rewards rewards;
        struct {
            int active, mode;
            u32 bits;                   /* Depends on the prompt. */
            int mask;
            u32 choice;
            int selection, invalid, cancel;
            int index, count, scroll, unk2C;
            int row, height, fade, showResultScroll;
            int cycleChoices, closing, opening, total;
            int unk50, unk54;
            char pad58[8];
            int cursor, sort;           /* cursor 0 for cards, 1 for choices, 2..9 for sorting */
            int *entries;               /* 0x68, display order to list index */
            int unk6C;
            int *cardIds;                /* 0x70, declaration lists use IDs directly */
            char pad74[0x20];
            union {
                char work[0x100];       /* 0x94 */
                u16 ids[128];
                u16 ritualTiles[128];
                int frameRows[3][16];
            };
            int options;                /* 0x194 */
            Ov002DialogButton buttons[3];
            int unk1F8, sliderX, sliderY, unk204;
            Ov002DialogScroll bar;      /* 0x208 */
        };
    };
} Ov002Dialog;

#endif /* GAME_OV002_DIALOG_H_ */
