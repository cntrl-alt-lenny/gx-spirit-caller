/* Which planes a menu fades in: PLANE_BG2 and the layer of its picture. */
#include "../game/ov000_story.h"

void Ov000_SetMenuPlanes(u32 planes) {
    gOv000_Story.window.menuPlanes = planes;
}
