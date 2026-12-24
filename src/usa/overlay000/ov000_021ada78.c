/* Calls the function that was chosen to load the menu. */
#include "../game/ov000_story.h"

void Ov000_RunMenuLoader(int size) {
    gOv000_Story.window.loadMenu(size);
}
