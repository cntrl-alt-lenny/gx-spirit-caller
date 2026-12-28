struct Ov002BoardView;
#include "../game/ov002_markers.h"

extern unsigned short gOv002_ActionMenu;
extern int Ov002_GetActiveSelectionKind(void);
extern int Ov002_GetFirstSelectionSide(void);
extern int Ov002_GetSelectionActionMask(int player, int area, u32 index);
extern void Ov002_SetBoardCursor(struct Ov002BoardMarkers *board, int player, int area, int index);

void Ov002_RefreshSelectableCards(Ov002BoardMarkers *board, int reset) {
    int setCursor;
    int side;
    int pass;
    int i;
    int count;
    int start;
    int selectionKind;

    if (gOv002_ActionMenu == 0) {
        return;
    }
    setCursor = reset;
    selectionKind = Ov002_GetActiveSelectionKind();
    switch (selectionKind) {
    case 2:
    case 3:
        return;
    }
    side = Ov002_GetFirstSelectionSide();
    for (pass = 0; pass < 2; pass++) {
        if (reset) {
            board->selectable[side] = 0;
            for (i = 0; i < 15; i++) {
                if (i == HAND) {
                    continue;
                }
                if (Ov002_GetSelectionActionMask(side, i, 0) & ~2) {
                    board->selectable[side] |= 1 << i;
                    if (setCursor) {
                        Ov002_SetBoardCursor(board, side, i, 0);
                    }
                    setCursor = 0;
                }
            }
        }
        board->selectable[side] &= 0xffff;
        count = board->entries.hands[side].count;
        if (count >= HAND_WINDOW) {
            count = HAND_WINDOW;
        }
        for (i = count - 1; i >= 0; i--) {
            start = board->entries.hands[side].first;
            if (Ov002_GetSelectionActionMask(side, HAND, i + start)) {
                board->selectable[side] |= 1 << (i + HAND_MASK_SHIFT);
                if (setCursor) {
                    Ov002_SetBoardCursor(board, side, HAND, i + start);
                }
                setCursor = 0;
            }
        }
        side ^= 1;
    }
}
