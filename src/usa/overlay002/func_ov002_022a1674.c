#include "game/ov002_dialog.h"

typedef struct { char pad[0xd4]; int inputDelay; } StateA;
typedef struct { char pad[0x52]; unsigned short held; } InputState;
typedef struct { unsigned short active; } Menu;
extern StateA data_ov002_022d0e4c;
extern InputState gKeys;
extern Menu data_ov002_022d19bc;
extern int Ov002_IsDialogBlocking(int *dialog);
extern int Ov002_HitTestDialog(Ov002Dialog *dialog, int currentPoint);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern void Touch_GetStartPoint(int *out_a, int *out_b);
extern int Ov002_HitTestBoardButtons(Menu *menu, int x, int y);

static inline int state_active(void) {
    return data_ov002_022d0e4c.inputDelay > 0;
}

int func_ov002_022a1674(Ov002Dialog *dialog) {
    int x, y;

    if (!dialog->active) {
        return 0;
    }
    switch (state_active()) {
    case 0:
        if (Touch_IsHeld() || Touch_IsReleased()) {
            if (!Ov002_HitTestDialog(dialog, 0)) {
                Touch_GetStartPoint(&x, &y);
                if (Ov002_HitTestBoardButtons(&data_ov002_022d19bc, x, y) < 0) {
                    if (Ov002_IsDialogBlocking((int *)dialog) || Ov002_HitTestDialog(dialog, 1)) {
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
