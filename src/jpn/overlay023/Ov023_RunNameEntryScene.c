#include "../game/scene.h"
#include "../game/ov023_core.h"

/* Runs the current step. Returns 1 when all are done. */
int Ov023_RunNameEntryScene(void) {
    Ov023Step step = gOv023_NameEntrySteps.steps[gOv023_NameEntry.step];

    if (step != 0) {
        if (step() != 0) {
            gOv023_NameEntry.step += 1;
            gOv023_NameEntry.unk4 = 0;
        }
        return 0;
    }
    return 1;
}
