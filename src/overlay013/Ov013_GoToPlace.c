#include "game/ov013_core.h"

/* Goes to a place and loads its picture. Normally the picture stays hidden until
 * Ov013_UpdateAcademy fades it in; with atOnce it is there right away. */
void Ov013_GoToPlace(int place, int atOnce) {
    AcademyWork *work = &gOv013_Work;

    gOv013_Scene.work.place = place;
    if (atOnce != 0) {
        Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG0);
    } else {
        Ov000_HidePlanes(SCREEN_SUB, PLANE_BG0);
    }
    Ov000_UpdateScreens();
    {
        int picture = Ov013_GetPlacePicture(work->place);
        int partOfDay = SysWork_GetPartOfDay();

        Ov000_SetBackground(0, picture, partOfDay);
    }
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG1);
}
