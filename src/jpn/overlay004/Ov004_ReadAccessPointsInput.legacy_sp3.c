#include "ov004_wifi.h"

extern const UiRect gOv004_AccessPointButtons[5];
extern u8 gOv004_AccessPointCursor;

void Ov004_ReadAccessPointsInput(void) {
    int i;

    if (gOv004_AccessPoints->scrollTask != 0) {
        return;
    }
    if (gOv004_AccessPoints->disabled != 0) {
        return;
    }

    if (Ov004_IsRectTouched(&gOv004_WholeScreen) != 0) {
        gOv004_AccessPoints->pressed = -1;
        for (i = 0; i < 5U; i++) {
            if (Ov004_IsRectTouched(&gOv004_AccessPointButtons[i]) != 0) {
                if (i < 4) {
                    gOv004_AccessPoints->pressed = i;
                    break;
                }
                Ov004_AnswerButtonBar(1);
                gOv004_AccessPointCursor = i;
                Ov004_ShowAccessPointCursor();
                return;
            }
        }
    }

    if (Ov004_IsRectReleased(&gOv004_WholeScreen) != 0) {
        for (i = 0; i < 4; i++) {
            if (Ov004_IsRectReleased(&gOv004_AccessPointButtons[i]) != 0) {
                if (gOv004_AccessPoints->pressed != i) {
                    break;
                }
                if (i >= gOv004_AccessPoints->visibleCount) {
                    Ov004_PlaySound(UI_SOUND_REFUSED);
                    break;
                }
                Ov004_AnswerButtonBar(1);
                gOv004_AccessPointCursor = i;
                Ov004_ShowAccessPointCursor();
                return;
            }
        }
    }

    if (Ov004_IsKeyPressed(UI_KEY_A) != 0) {
        Ov004_AnswerButtonBar(1);
        Ov004_LockScrollBar();
        return;
    }
    if (Ov004_IsKeyPressed(UI_KEY_B) != 0) {
        Ov004_AnswerButtonBar(0);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_L) != 0) {
        Ov004_ScrollAccessPointsDown();
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_L) != 0) {
        gOv004_AccessPoints->refused = 0;
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_R) != 0) {
        Ov004_ScrollAccessPointsUp();
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_R) != 0) {
        gOv004_AccessPoints->refused = 0;
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP) != 0) {
        Ov004_MoveAccessPointCursor(1);
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_UP) != 0) {
        gOv004_AccessPoints->refused = 0;
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN) != 0) {
        Ov004_MoveAccessPointCursor(3);
        return;
    }
    if (Ov004_IsKeyReleased(UI_KEY_DOWN) != 0) {
        gOv004_AccessPoints->refused = 0;
    }
}
