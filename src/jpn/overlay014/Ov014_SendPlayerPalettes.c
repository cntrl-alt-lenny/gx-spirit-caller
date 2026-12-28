#include "../game/ov014_core.h"

#define NCLR_COLOURS 0x28           /* where the colours are in the file */

/* At the vertical blank: sends the colours of new hair and a new face, which cannot be written
 * while the screen is drawn. */
void Ov014_SendPlayerPalettes(void) {
    int i;

    for (i = 0; i < 2; i++) {
        int palette;

        switch (i) {
        case 0:
            palette = 0;
            break;
        case 1:
            palette = 1;
            break;
        }
        if (gOv014_PlayerPalettes[i] != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(gOv014_PlayerPalettes[i] + NCLR_COLOURS, palette << 9,
                EXTENDED_PALETTE_SIZE);
            Vram_EndSpritePaletteLoad();
            Task_InvokeLocked(gOv014_PlayerPalettes[i]);
            gOv014_PlayerPalettes[i] = 0;
        }
    }
}
