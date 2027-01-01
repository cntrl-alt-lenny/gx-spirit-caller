#include "game/ov004_cursor_moves.h"
#include "game/ov004_setup_state.h"
#include "ov004_wifi.h"

/* Moves the cursor up (UI_MOVE_UP) or down; the list scrolls at its ends. */
void Ov004_MoveAccessPointCursor(int direction) {
    int moved = 1;

    switch (gOv004_AccessPointCursor) {
    case 0:
        if (direction == UI_MOVE_UP) {
            if (gOv004_AccessPointScroll == 0) {
                gOv004_AccessPointCursor = 4;
            } else {
                Ov004_PlaySound(UI_SOUND_SCROLL);
                gOv004_AccessPoints->scrollTask =
                    Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsUp, 0, UI_TASK_PRIORITY);
                return;
            }
        } else if (gOv004_AccessPoints->visibleCount > 1) {
            gOv004_AccessPointCursor++;
        } else {
            moved = 0;
        }
        break;
    case 1:
    case 2:
        if (direction == UI_MOVE_UP) {
            gOv004_AccessPointCursor--;
        } else if (gOv004_AccessPoints->visibleCount > gOv004_AccessPointCursor + 1) {
            gOv004_AccessPointCursor++;
        } else {
            moved = 0;
        }
        break;
    case 3:
        if (direction == UI_MOVE_UP) {
            gOv004_AccessPointCursor--;
        } else {
            Ov004_ScrollAccessPointsDown();
            return;
        }
        break;
    case 4:
        if (direction == UI_MOVE_UP) {
            moved = 0;
        } else {
            gOv004_AccessPointScroll = 0;
            gOv004_AccessPointCursor = 0;
            Ov004_DrawAccessPoints();
            Ov004_SetScrollPosition(0);
        }
        break;
    }

    if (moved == 0) {
        if (gOv004_AccessPoints->refused == 0) {
            Ov004_PlaySound(UI_SOUND_REFUSED);
            gOv004_AccessPoints->refused = 1;
        }
    } else {
        Ov004_PlaySound(UI_SOUND_CURSOR);
        Ov004_ShowAccessPointCursor();
    }
}
