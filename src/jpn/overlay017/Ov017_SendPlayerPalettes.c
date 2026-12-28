#include "../game/ov017_core.h"

#define NCLR_COLOURS 0x28           /* where the colours are in the file */

/* At the vertical blank: sends the colours of new clothes, a new disk and a new spirit, which
 * cannot be written while the screen is drawn. */
void Ov017_SendPlayerPalettes(void) {
    int i;
    int palette;

    for (i = 0; i < 3; i++) {
        switch (i) {
        case 0:
            palette = PART_CLOTHES;
            break;
        case 1:
            palette = PART_DISK;
            break;
        case 2:
            palette = PART_SPIRIT;
            break;
        }
        if (gOv017_PlayerPalettes[i]) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(gOv017_PlayerPalettes[i] + NCLR_COLOURS, palette << 9,
                EXTENDED_PALETTE_SIZE);
            Vram_EndSpritePaletteLoad();
            Task_InvokeLocked(gOv017_PlayerPalettes[i]);
            gOv017_PlayerPalettes[i] = 0;
        }
    }
}
