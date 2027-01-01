#include "../game/ov022_core.h"

/* Makes the colours of both backgrounds paler. 0x100 keeps them as they are in the files, 0 is
 * grey. Ov022_VBlank shows the result. */
void Ov022_SetBackgroundSaturation(int saturation) {
    u32 countAndChange = ((u32)(u16)saturation << 16) | BG_COLOURS;

    Ov022_AdjustSaturation(gOv022_GameOver.colours[UPPER], gOv022_GameOver.shownColours[UPPER],
        countAndChange);
    Ov022_AdjustSaturation(gOv022_GameOver.colours[LOWER], gOv022_GameOver.shownColours[LOWER],
        countAndChange);
    gOv022_GameOver_ColoursChangedBase.coloursChanged = 1;
}
