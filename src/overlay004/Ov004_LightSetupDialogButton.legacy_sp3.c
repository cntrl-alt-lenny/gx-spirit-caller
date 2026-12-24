#include "ov004_wifi.h"

/* The row of button i of the dialog in a table. */
#define BUTTON_ROW(table, i) \
    table[gOv004_SetupDialog->layout][gOv004_SetupDialogButtonSlots[gOv004_SetupDialog->layout][i]]

extern const u8 gOv004_SetupDialogButtonCells[][DIALOG_BUTTONS];
extern const u8 gOv004_SetupDialogButtonSlots[][2];
extern const UiPoint gOv004_SetupDialogButtonPositions[][2];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn gOv004_SetupDialogButtonY[][2];

void Ov004_LightSetupDialogButton(int i) {
    Ov004_CopyCell(UI_BOTTOM, gOv004_SetupDialogButtonCells[gOv004_SetupDialog->layout][i] + 1,
                   Ov004_GetSpriteEntry(gOv004_SetupDialog->buttons[i], 0));
    Ov004_SetSpritePosition(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE,
                            BUTTON_ROW(gOv004_SetupDialogButtonPositions, i).x,
                            BUTTON_ROW(gOv004_SetupDialogButtonY, i)[0]);
    Ov004_SetSpritePriority(gOv004_SetupDialog->buttons[i], UI_WHOLE_SPRITE, 0);
}
