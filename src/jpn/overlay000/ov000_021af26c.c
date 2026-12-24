#include "../game/ov000_story.h"

void Ov000_SetMenuLoader(void (*load)(int size)) {
    gOv000_Story.window.loadMenu = load;
}
