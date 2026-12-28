#include "../game/ov019_core.h"

#define NCLR_COLOURS 0x28           /* where the colours are in the file */

/* At the vertical blank: sends the colours of new portraits, which cannot be written while the
 * screen is drawn. */
void Ov019_SendPortraitPalettes(void) {
    if (gOv019_PortraitPalettes[0] != 0) {
        GX_BeginLoadOBJExtPltt();
        GX_LoadOBJExtPltt(gOv019_PortraitPalettes[0] + NCLR_COLOURS, EXTENDED_PALETTE_SIZE,
            EXTENDED_PALETTE_SIZE);
        Vram_EndSpritePaletteLoad();
        Task_InvokeLocked(gOv019_PortraitPalettes[0]);
        gOv019_PortraitPalettes[0] = 0;
    }
    if (gOv019_PortraitPalettes[1] != 0) {
        GX_BeginLoadOBJExtPltt();
        GX_LoadOBJExtPltt(gOv019_PortraitPalettes[1] + NCLR_COLOURS, 0, EXTENDED_PALETTE_SIZE);
        Vram_EndSpritePaletteLoad();
        Task_InvokeLocked(gOv019_PortraitPalettes[1]);
        gOv019_PortraitPalettes[1] = 0;
    }
}
