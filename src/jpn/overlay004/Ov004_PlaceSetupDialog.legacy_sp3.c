#include "ov004_wifi.h"

/* The row of button i of the dialog in a table. */
#define BUTTON_ROW(table, i) \
    table[gOv004_SetupDialog->layout][gOv004_SetupDialogButtonSlots[gOv004_SetupDialog->layout][i]]

extern const UiPoint gOv004_SetupDialogTextOffset;
extern const u8 gOv004_SetupDialogButtonCounts[];
extern const u8 gOv004_SetupDialogButtonSlots[][2];
extern const UiPoint gOv004_SetupDialogPositions[];
/* Two labels in one table of sizes: gOv004_SetupDialogWidths is the width of a layout and
 * gOv004_SetupDialogHeights, read through .x, its height. */
extern const UiPoint gOv004_SetupDialogWidths[];
extern const UiPoint gOv004_SetupDialogHeights[];
extern const UiPoint gOv004_SetupDialogButtonPositions[][2];

void Ov004_PlaceSetupDialog(int y) {
    int i;
    int top, bottom;
    UiRect rect;

    Ov004_SetSpritePosition(gOv004_SetupDialog->panel, UI_WHOLE_SPRITE,
                            gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x, y);
    Ov004_SetSpritePosition(gOv004_SetupDialog->label, UI_WHOLE_SPRITE,
                            gOv004_SetupDialogTextOffset.x +
                            gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x,
                            y + gOv004_SetupDialogTextOffset.y);
    Ov004_HideEntriesOffScreen(gOv004_SetupDialog->panel, y);
    Ov004_HideEntriesOffScreen(gOv004_SetupDialog->label, y);

    for (i = 0; i < gOv004_SetupDialogButtonCounts[gOv004_SetupDialog->layout]; i++) {
        Ov004_SetSpritePosition(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE,
                                BUTTON_ROW(gOv004_SetupDialogButtonPositions, i).x,
                                y + BUTTON_ROW(gOv004_SetupDialogButtonPositions, i).y -
                                gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].y);
        Ov004_HideEntriesOffScreen(gOv004_SetupDialog->buttons[i], y);
    }

    top = y & 0xff;
    if (top >= 192) {
        top = bottom = 0;
    } else {
        bottom = top + gOv004_SetupDialogHeights[gOv004_SetupDialog->layout].x;
    }
    if (bottom > 192) {
        bottom = 192;
    }
    Ov004_SetRect(gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x, top,
                  gOv004_SetupDialogPositions[gOv004_SetupDialog->layout].x +
                  gOv004_SetupDialogWidths[gOv004_SetupDialog->layout].x, bottom, &rect);
    Ov004_SetWindowRect(UI_BOTTOM, 0, &rect);
}
