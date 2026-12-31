#include "../game/ov013_core.h"

void Ov013_FreeOptionalWorkBlock(void) {
    AcademyWork *work = &gOv013_Work;

    if (gOv013_Scene.work.optionalBlock == 0) {
        return;
    }
    Memory_FreeBlock(work->optionalBlock);
}
