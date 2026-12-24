#include "../game/ov010_core.h"

/* Frees what Ov010_LoadSpriteBanks loaded; the banks themselves lie inside the two files. */
void Ov010_FreeSpriteBanks(void **animationFile, void **cellFile, AnimationBank **animationBank,
    CellBank **cellBank) {
    if (*animationFile != 0) {
        Task_Invoke(*animationFile);
        *animationFile = 0;
    }
    if (*cellFile != 0) {
        Task_Invoke(*cellFile);
        *cellFile = 0;
    }
}
