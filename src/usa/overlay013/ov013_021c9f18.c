#include "../game/ov013_core.h"

/* Frees a file, if there is one. Nothing in this overlay loads it. */
void func_ov013_021c9f18(void) {
    AcademyScene *scene = &gOv013_Scene;    /* two pointers to one member, only to match */
    AcademyWork *work = &gOv013_Work;

    if (scene->work.unk208 == 0) {
        return;
    }
    Task_InvokeLocked(work->unk208);
}
