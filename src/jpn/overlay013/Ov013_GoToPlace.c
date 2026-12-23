#include "../game/ov013_core.h"

/* Goes to a place and loads its picture. Normally the picture stays hidden until
 * Ov013_UpdateAcademy fades it in; with atOnce it is there right away. */
void Ov013_GoToPlace(int place, int atOnce) {
    AcademyWork *work = &gOv013_Work;

    gOv013_Scene.work.place = place;
    if (atOnce != 0) {
        func_ov000_021ab3dc(1, PLANE_BG0);
    } else {
        func_ov000_021ab40c(1, PLANE_BG0);
    }
    func_ov000_021ab818();
    {
        int picture = Ov013_GetPlacePicture(work->place);
        int partOfDay = func_02013980();

        func_ov000_021af474(0, picture, partOfDay);
    }
    func_ov000_021ab3dc(1, PLANE_BG1);
}
