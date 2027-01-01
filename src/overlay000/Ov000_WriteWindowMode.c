#include "game/ov000_story.h"

/* Three bits: window 0, window 1 and the window of the sprites. */
void Ov000_WriteWindowMode(int screen, int mode) {
    switch (screen) {
    case SCREEN_MAIN:
        REG_DISPCNT = (REG_DISPCNT & ~WINDOWS_MASK) | (mode << 13);
        break;
    case SCREEN_SUB:
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~WINDOWS_MASK) | (mode << 13);
        break;
    }
}
