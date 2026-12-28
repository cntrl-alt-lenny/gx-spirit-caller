#include "../game/ov002_view.h"

extern void Touch_GetStartPoint(int *, int *);
extern int Ov002_HitTestActionMenu(Ov002ActionMenu *menu, int x, int y);

int Ov002_CanTouchBoard(Ov002BoardMarkers *board) {
    int x;
    int y;

    if (gOv002_DuelScene.inputState == 1) {
        Touch_GetStartPoint(&x, &y);
        if (Ov002_HitTestActionMenu(&gOv002_ActionMenu, x, y) >= 0) {
            return 0;
        }
    }
    return 1;
}
