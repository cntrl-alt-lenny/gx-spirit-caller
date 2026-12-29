#include "../game/ov013_core.h"

void Ov013_FreeOptionalWorkBlock(void) {
    AcademyScene *scene = &gOv013_Scene;    /* The test and the free use different labels. */
    AcademyWork *work = &gOv013_Work;

    if (scene->work.optionalBlock == 0) {
        return;
    }
    Memory_FreeBlock(work->optionalBlock);
}
