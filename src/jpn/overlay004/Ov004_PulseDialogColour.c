#include "ov004_wifi_task.h"

/* The last colour of the third palette of the lower screen */
#define DIALOG_COLOUR (((volatile u16 *)DB_BG_PALETTE(2))[15])

/* The text of the dialog goes from black to white and back. */
void Ov004_PulseDialogColour(void) {
    int grey = (gSharedState.vblanks + gSave.playTime) & 63;

    if (grey >= 32) {
        grey = 31 - (grey - 32);
    }
    DIALOG_COLOUR = grey | (grey << 5) | (grey << 10);
}
