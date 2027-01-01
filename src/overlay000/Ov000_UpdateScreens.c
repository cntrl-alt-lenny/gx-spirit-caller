#include "game/ov000_story.h"

#define WINDOWS 2

/* Once a frame: writes what has changed to the registers of both screens. */
void Ov000_UpdateScreens(void) {
    int i, j;
    WindowPlanes *window;
    ScreenState *screen;

    Ov000_UpdateFade();
    i = 0;
    for (; i < 2; i++) {
        screen = &gOv000_Screens.states[i];
        if (screen->planes != screen->lastPlanes) {
            switch (i) {
            case SCREEN_MAIN:
                REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(screen->planes);
                break;
            case SCREEN_SUB:
                REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK) | PLANES(screen->planes);
                break;
            }
            screen->lastPlanes = screen->planes;
        }

        if (screen->blendChanged) {
            screen->blendChanged = 0;
            {
                int weight2 = screen->secondWeight;
                int weight1 = screen->firstWeight;
                int second = screen->blendSecond;
                int first = screen->blendFirst;

                switch (i) {
                case SCREEN_MAIN:
                    G2x_SetBlendAlpha_(&REG_BLDCNT, first, second, weight1, weight2);
                    break;
                case SCREEN_SUB:
                    G2x_SetBlendAlpha_(&REG_DB_BLDCNT, first, second, weight1, weight2);
                    break;
                }
            }
        } else {
            int weight2 = screen->secondWeight;
            int weight1 = screen->firstWeight;

            if (screen->lastWeights != (u16)(weight1 | weight2 << 5)) {
                u16 effect;

                /* The bit of blending is masked away, not picked out, so the else never runs. */
                switch (i) {
                case SCREEN_MAIN:
                    effect = REG_BLDCNT & ~BLDCNT_BLEND;
                    break;
                case SCREEN_SUB:
                    effect = REG_DB_BLDCNT & ~BLDCNT_BLEND;
                    break;
                default:
                    effect = 0;
                    break;
                }
                if (effect != BLDCNT_BLEND) {
                    int second = screen->blendSecond;
                    int first = screen->blendFirst;

                    switch (i) {
                    case SCREEN_MAIN:
                        G2x_SetBlendAlpha_(&REG_BLDCNT, first, second, weight1, weight2);
                        break;
                    case SCREEN_SUB:
                        G2x_SetBlendAlpha_(&REG_DB_BLDCNT, first, second, weight1,
                            weight2);
                        break;
                    }
                } else {
                    switch (i) {
                    case SCREEN_MAIN:
                        REG_BLDALPHA = weight1 | weight2 << 8;
                        break;
                    case SCREEN_SUB:
                        REG_DB_BLDALPHA = weight1 | weight2 << 8;
                        break;
                    }
                }
                screen->lastWeights = (u16)(screen->firstWeight | screen->secondWeight << 5);
            }
        }

        if (screen->brightChanged) {
            screen->brightChanged = 0;
            if (screen->wholeScreen) {
                switch (i) {
                case SCREEN_MAIN:
                    (void)REG_BLDCNT;
                    break;
                case SCREEN_SUB:
                    (void)REG_DB_BLDCNT;
                    break;
                }
                {
                    int brightness = screen->brightness;

                    switch (i) {
                    case SCREEN_MAIN:
                        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, brightness);
                        break;
                    case SCREEN_SUB:
                        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, brightness);
                        break;
                    }
                }
                Ov000_StopBrightnessEffect(i);
            } else {
                int brightness = screen->brightness;
                int planes = screen->brightPlanes;

                switch (i) {
                case SCREEN_MAIN:
                    G2x_SetPlaneBrightness(&REG_BLDCNT, planes, brightness);
                    break;
                case SCREEN_SUB:
                    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, planes, brightness);
                    break;
                }
            }
        } else if (screen->brightness != screen->lastBrightness) {
            if (screen->wholeScreen) {
                {
                    int brightness = screen->brightness;

                    switch (i) {
                    case SCREEN_MAIN:
                        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, brightness);
                        break;
                    case SCREEN_SUB:
                        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, brightness);
                        break;
                    }
                }
                Ov000_StopBrightnessEffect(i);
            } else {
                int brightness = screen->brightness;
                int planes = screen->brightPlanes;

                switch (i) {
                case SCREEN_MAIN:
                    G2x_SetPlaneBrightness(&REG_BLDCNT, planes, brightness);
                    break;
                case SCREEN_SUB:
                    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, planes, brightness);
                    break;
                }
            }
            screen->lastBrightness = screen->brightness;
        }
        screen->weightsChanged = 0;

        for (j = 0; j < WINDOWS; j++) {
            window = &screen->windows[j].planes;
            if (window->changed) {
                Ov000_WriteScreenWindow(i, j, window->inside, screen->outside);
                window->changed = 0;
            }
        }
        if (screen->windowMode != screen->lastWindowMode) {
            Ov000_WriteWindowMode(i, screen->windowMode);
            screen->lastWindowMode = screen->windowMode;
        }
    }
}
