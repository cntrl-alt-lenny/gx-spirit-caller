#include "../game/ov000_story.h"

/* Clears the state of both screens and the fade behind it, and turns the windows off. */
void Ov000_InitScreens(void) {
    Fill32(0, &gOv000_Screens, sizeof(gOv000_Screens));
    REG_DISPCNT &= ~WINDOWS_MASK;
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
}
