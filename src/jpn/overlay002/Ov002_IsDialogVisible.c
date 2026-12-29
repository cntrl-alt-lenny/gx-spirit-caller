struct Ov002ActionMenu;
#include "../game/ov002_view.h"
#include "../game/scene2d.h"
#include "../game/ov002_dialog.h"

extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern void Touch_GetStartPoint(int *out_a, int *out_b);
extern int Ov002_HitTestBoardButtons(struct Ov002ActionMenu *menu, int x, int y);

static inline int state_active(void) {
    return gOv002_DuelScene.inputDelay > 0;
}

int Ov002_IsDialogVisible(Ov002Dialog *dialog) {
    int x, y;

    if (!dialog->active) {
        return 0;
    }
    switch (state_active()) {
    case 0:
        if (Touch_IsHeld() || Touch_IsReleased()) {
            if (!Ov002_HitTestDialog(dialog, 0)) {
                Touch_GetStartPoint(&x, &y);
                if (Ov002_HitTestBoardButtons(&gOv002_ActionMenu, x, y) < 0) {
                    if (Ov002_IsDialogBlocking(dialog) || Ov002_HitTestDialog(dialog, 1)) {
                        return 0;
                    }
                }
            }
        }
        if (gKeys.held & 0x300) {
            return 0;
        }
    }
    return 1;
}
