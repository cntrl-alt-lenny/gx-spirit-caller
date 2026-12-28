#include "../game/ov016_core.h"

#define NCLR_COLOURS 0x28           /* where the colours are in the file */

/* At the vertical blank: sends the colours of a new friend, which cannot be written while the
 * screen is drawn. */
void Ov016_SendFriendPalettes(void) {
    int i;

    for (i = 0; i < PARTS; i++) {
        int palette;

        switch (i) {
        case PART_HAIR:
            palette = 0;
            break;
        case PART_FACE:
            palette = 1;
            break;
        case PART_CLOTHES:
            palette = 2;
            break;
        case PART_DISK:
            palette = 3;
            break;
        case PART_SPIRIT:
            palette = 4;
            break;
        }
        if (gOv016_FriendPalettes[i] != 0) {
            GX_BeginLoadOBJExtPltt();
            GX_LoadOBJExtPltt(gOv016_FriendPalettes[i] + NCLR_COLOURS, palette << 9,
                EXTENDED_PALETTE_SIZE);
            Vram_EndSpritePaletteLoad();
            Task_InvokeLocked(gOv016_FriendPalettes[i]);
            gOv016_FriendPalettes[i] = 0;
        }
    }
}
