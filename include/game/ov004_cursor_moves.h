#ifndef GAME_OV004_CURSOR_MOVES_H_
#define GAME_OV004_CURSOR_MOVES_H_

enum { UI_MOVE_LEFT, UI_MOVE_UP, UI_MOVE_RIGHT, UI_MOVE_DOWN, UI_MOVE_COUNT };
typedef signed char UiCursorMoves[UI_MOVE_COUNT];

/* Negative destinations have different meanings on each screen. */
enum { SLOT_STAY = -1, SLOT_PREVIOUS = -2 };
enum { PAD_ABOVE = -1, PAD_BELOW = -2 };
enum {
    KEY_ABOVE_LAST = -1,
    KEY_ABOVE_FIRST_BUTTON = -2, KEY_ABOVE_SECOND_BUTTON = -3,
    KEY_BELOW_FIRST_BUTTON = -4, KEY_BELOW_SECOND_BUTTON = -5
};

extern const UiCursorMoves gOv004_KeyboardCursorMoves[53];
extern const UiCursorMoves gOv004_NumberPadCursorMoves[14];
extern const UiCursorMoves gOv004_SlotMenuMoves[2][4];

#endif
