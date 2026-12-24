/* Draws the chosen line of the menu once more on sprites, half transparent. */
#include "../game/ov000_story.h"

void Ov000_DrawChosenLabel(int choice) {
    char text[64];
    Vec3 position;
    const MenuLine *lines = gOv000_MenuLayouts[gOv000_Story.window.size].choices;
    void *label = &data_ov000_021c755c;

    Ov000_CopyLine(data_ov000_021c7580, choice - 1, text);
    Ov000_SetLabelText(label, text, 12);
    position.x = (Ov000_FindCentredX(text, 12, 256) - 1) << 12;
    position.y = lines[choice - 1].y << 12;
    position.z = 0;
    Ov000_SetLabelPosition(label, position);
    Ov000_DrawLabel(label);
    ((Label *)label)->blend = 1;
}
