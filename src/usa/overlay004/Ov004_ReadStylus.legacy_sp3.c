#include "ov004_wifi.h"

#define REPEAT_START 40
#define REPEAT_NEXT 47

extern u8 gOv004_StylusFrames;

struct TouchSample;                 /* Touch in game/touch_panel.h */
extern void TP_GetCalibratedPoint(struct TouchSample *result, const struct TouchSample *raw);
extern u32 TP_GetLatestIndexInAuto(void);

/* Takes the newest of the last four samples that is a touch, and works out whether the stylus was
 * put down or lifted. Holding it repeats like a key. */
void Ov004_ReadStylus(void) {
    Touch touch;
    int wasHeld = gOv004_Input->penHeld ? 1 : 0;
    int i;
    u8 held = FALSE;
    int index = TP_GetLatestIndexInAuto();
    int changed;

    gOv004_Input->lastPoint = gOv004_Input->point;
    for (i = 0; i < TOUCH_SAMPLES - 1; i++, index = FX_ModS32(index + TOUCH_SAMPLES - 1,
                                                              TOUCH_SAMPLES)) {
        if (gOv004_Input->samples[index].touch == 1 && gOv004_Input->samples[index].invalid == 0) {
            held = TRUE;
            TP_GetCalibratedPoint((struct TouchSample *)&touch,
                                  (struct TouchSample *)&gOv004_Input->samples[index]);
            Ov004_SetPoint(touch.x, touch.y, &gOv004_Input->point);
            break;
        }
    }

    changed = held ^ wasHeld;
    gOv004_Input->penDown = held & changed;
    gOv004_Input->penUp = wasHeld & changed;
    gOv004_Input->penHeld = held;
    gOv004_Input->penRepeat = gOv004_Input->penDown;

    if (!held) {
        gOv004_StylusFrames = 0;
        return;
    }
    gOv004_StylusFrames++;
    if (gOv004_StylusFrames == REPEAT_START) {
        gOv004_Input->penRepeat = TRUE;
        return;
    }
    if (gOv004_StylusFrames == REPEAT_NEXT) {
        gOv004_Input->penRepeat = TRUE;
        gOv004_StylusFrames = REPEAT_START;
    }
}
