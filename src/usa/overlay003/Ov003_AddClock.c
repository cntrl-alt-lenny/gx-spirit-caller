#include "../game/ov003_core.h"

#define CLOCK_X 24
#define CLOCK_Y 144

/* The clock of a Wi-Fi duel, as long as the player has something to choose. The last four seconds
 * blink in red. */
void Ov003_AddClock(Janken *janken) {
    int isHidden = 0;
    int isOpponent = gOv003_SceneState.result < 0;
    int control = gDuelPlayerControls[gSharedState.player ^ isOpponent];
    int blink;

    switch (control) {
    case CONTROL_COMPUTER:
    case CONTROL_REMOTE:
        isHidden = 1;
        break;
    }
    switch (janken->step) {
    case STEP_CHOOSE_HAND:
        isHidden = 0;
        break;
    case STEP_CHOOSE_ORDER:
        break;
    default:
        return;
    }
    if (isHidden) {
        return;
    }
    Ov003_AddSprite(janken, ENGINE_SUB, janken->clock.sprites[CLOCK_FACE], 0, CLOCK_X, CLOCK_Y, 1,
        0, CLOCK_PICTURE, CLOCK_COLOURS);
    if (janken->timer < 360) {
        Ov003_AddSprite(janken, ENGINE_SUB, janken->clock.sprites[CLOCK_DIGITS], -1, CLOCK_X,
            CLOCK_Y, 0, 0, CLOCK_PICTURE, CLOCK_COLOURS);
    } else {
        if (janken->timer % 60 == 0) {
            PLAY_SOUND(SOUND_TIME_HURRY);
        }
        blink = (janken->timer >> 2) & 1;
        Ov003_AddSprite(janken, ENGINE_SUB, janken->clock.sprites[CLOCK_RED_DIGITS], -1, CLOCK_X,
            CLOCK_Y, blink, 0, CLOCK_PICTURE, CLOCK_COLOURS);
        Ov003_AddSprite(janken, ENGINE_SUB, janken->clock.sprites[CLOCK_DIGITS], -1, CLOCK_X,
            CLOCK_Y, 1 - blink, 0, CLOCK_PICTURE, CLOCK_COLOURS);
    }
}
