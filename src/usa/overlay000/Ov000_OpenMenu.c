/* Written as choices[choice - 1] the places of the cursor give other instructions. */
#include "../game/ov000_story.h"

void Ov000_OpenMenu(u32 size, char *heading, char *choices, u32 back) {
    const MenuLine *lines = gOv000_MenuLayouts[size].choices;

    gOv000_Story.window.menuPhase = MENU_PHASE_STARTS;
    gOv000_Story.window.confirmed = 0;
    gOv000_Story.window.size = size;
    gOv000_Story.window.heading = heading;
    gOv000_Story.window.choices = choices;
    gOv000_Story.window.choice = 1;
    gOv000_Story.window.cursor.x = (lines + gOv000_Story.window.choice)[-1].x << 12;
    gOv000_Story.window.cursor.y = ((lines + gOv000_Story.window.choice)[-1].y - 1) << 12;
    gOv000_Story.window.back = back;
}
