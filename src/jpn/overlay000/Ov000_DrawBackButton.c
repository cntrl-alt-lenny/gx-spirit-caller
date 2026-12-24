/* Draws the back button of the menu, half transparent. Frame 1 is the pressed one. */
#include "../game/ov000_story.h"

int Ov000_DrawBackButton(Ov000Button *button) {
    Point position;
    int frame = 0;

    position.x = button->x << 12;
    position.y = button->y << 12;
    if (button->state == BUTTON_PRESSED) {
        frame = 1;
    }
    Ov000_AddButtonSprite(button->animation, frame, 0, 16, &position, 1);
    return 0;
}
