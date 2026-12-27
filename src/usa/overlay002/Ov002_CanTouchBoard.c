#include "../game/ov002_view.h"

extern void Touch_GetStartPoint(int *, int *);
extern int Ov002_HitTestActionMenu(void *menu, int, int);

int Ov002_CanTouchBoard(void *board) {
    int x;
    int y;

    if (data_ov002_022d0e4c.inputState == 1) {
        Touch_GetStartPoint(&x, &y);
        if (Ov002_HitTestActionMenu(&data_ov002_022d19bc, x, y) >= 0) {
            return 0;
        }
    }
    return 1;
}
