#include "ov004_wifi.h"

/* The row of button i of the dialog in a table. */
#define BUTTON_ROW(table, i) \
    table[gOv004_SetupDialog->layout][gOv004_SetupDialogButtonSlots[gOv004_SetupDialog->layout][i]]

extern const u8 gOv004_SetupDialogButtonCounts[];
extern const u8 gOv004_SetupDialogButtonSlots[][2];
/* Two labels in one table of byte pairs: gOv004_SetupDialogKeyAButtons is the button for key 1 and
 * gOv004_SetupDialogKeyBButtons the one for key 2. */
extern s8 gOv004_SetupDialogKeyAButtons[][2];
extern s8 gOv004_SetupDialogKeyBButtons[][2];
extern const UiPoint gOv004_SetupDialogButtonSizes[];
extern const UiPoint gOv004_SetupDialogButtonPositions[][2];

/* Pick the dialog button under the stylus or bound to a key, then activate it. */
void Ov004_UpdateSetupDialog(UiTask *task, void *arg) {
    UiRect rect;
    int i;

    for (i = 0; i < gOv004_SetupDialogButtonCounts[gOv004_SetupDialog->layout]; i++) {
        Ov004_MakeRect(&BUTTON_ROW(gOv004_SetupDialogButtonPositions, i),
                       &gOv004_SetupDialogButtonSizes[gOv004_SetupDialog->layout], &rect);
        if (Ov004_IsRectTouched(&rect)) {
            gOv004_SetupDialog->selected = i;
            break;
        }
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        gOv004_SetupDialog->selected = gOv004_SetupDialogKeyAButtons[gOv004_SetupDialog->layout][0];
    }
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        gOv004_SetupDialog->selected = gOv004_SetupDialogKeyBButtons[gOv004_SetupDialog->layout][0];
    }

    for (i = 0; i < gOv004_SetupDialogButtonCounts[gOv004_SetupDialog->layout]; i++) {
        if (i == gOv004_SetupDialog->selected) {
            Ov004_LightSetupDialogButton(i);
            return;
        }
    }
    gOv004_SetupDialog->selected = -1;
}
