#include "../game/ov000_story.h"

int Ov000_IsMenuDone(void) {
    return gOv000_Story.window.menuPhase == MENU_PHASE_DONE;
}
