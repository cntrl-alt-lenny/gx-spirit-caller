#include "ov004_wifi_task.h"

#define DIALOG_COLOUR (*(volatile u16 *)0x0500045e)     /* the last one of DB_BG_PALETTE(2) */

/* The text of the dialog goes from black to white and back. */
void Ov004_PulseDialogColour(void) {
    int grey = (gSharedState.unk2c + gSave.playTime) & 63;

    if (grey >= 32) {
        grey = 31 - (grey - 32);
    }
    DIALOG_COLOUR = grey | (grey << 5) | (grey << 10);
}
