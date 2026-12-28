#include "../game/ov013_core.h"

/* Frees a block of memory, if there is one. Nothing in this overlay sets it. */
void Ov013_FreeOptionalWorkBlock(void) {
    AcademyScene *scene = &gOv013_Scene;    /* two pointers to one member, only to match */
    AcademyWork *work = &gOv013_Work;

    if (scene->work.unk208 == 0) {
        return;
    }
    Task_InvokeLocked(work->unk208);
}
