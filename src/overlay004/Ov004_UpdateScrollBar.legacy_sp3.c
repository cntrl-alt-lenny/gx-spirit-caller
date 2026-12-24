#include "ov004_wifi.h"

/* Task: lets the stylus work the scroll bar. */
void Ov004_UpdateScrollBar(UiTask *task, void *arg) {
    gOv004_ScrollBar->event = SCROLL_EVENT_NONE;
    switch (gOv004_ScrollBar->state) {
    case SCROLL_IDLE:
        if (gOv004_ScrollBar->disabled) {
            return;
        }
        switch (Ov004_GetTouchedScrollPart()) {
        case SCROLL_PART_THUMB:
            if (gOv004_ScrollBar->size == 0) {
                return;
            }
            Ov004_PlaySound(UI_SOUND_DRAG);
            Ov004_SetSoundVolume(0);
            gOv004_ScrollBar->event = SCROLL_EVENT_GRABBED;
            Ov004_GetStylusPoint(&gOv004_ScrollBar->grabbedAt);
            gOv004_ScrollBar->grabbedPosition = gOv004_ScrollBar->position;
            gOv004_ScrollBar->state = SCROLL_DRAGGED;
            break;
        case SCROLL_PART_ARROW_UP:
            Ov004_PressScrollArrow(SCROLL_ARROW_UP);
            break;
        case SCROLL_PART_ARROW_DOWN:
            Ov004_PressScrollArrow(SCROLL_ARROW_DOWN);
            break;
        case SCROLL_PART_TRACK:
            Ov004_JumpScrollBar();
            break;
        }
        break;
    case SCROLL_DRAGGED:
        Ov004_DragScrollBar();
        break;
    case SCROLL_ARROW_UP:
        if (Ov004_GetHeldScrollArrow(SCROLL_PART_ARROW_UP) != SCROLL_PART_ARROW_UP) {
            gOv004_ScrollBar->event = SCROLL_EVENT_UP_RELEASED;
            gOv004_ScrollBar->state = SCROLL_IDLE;
        } else if (Ov004_GetTouchedScrollPart() == SCROLL_PART_ARROW_UP) {
            Ov004_PressScrollArrow(SCROLL_ARROW_UP);
        }
        break;
    case SCROLL_ARROW_DOWN:
        if (Ov004_GetHeldScrollArrow(SCROLL_PART_ARROW_DOWN) != SCROLL_PART_ARROW_DOWN) {
            gOv004_ScrollBar->event = SCROLL_EVENT_DOWN_RELEASED;
            gOv004_ScrollBar->state = SCROLL_IDLE;
        } else if (Ov004_GetTouchedScrollPart() == SCROLL_PART_ARROW_DOWN) {
            Ov004_PressScrollArrow(SCROLL_ARROW_DOWN);
        }
        break;
    }
}
