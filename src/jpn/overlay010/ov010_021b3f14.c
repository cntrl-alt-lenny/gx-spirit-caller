#include "../game/ov010_core.h"

/* "Tutorial" in the table of scenes. */
int Ov010_RunTutorialScene(void) {
    return Ov010_RunSteps(gOv010_TutorialSteps);
}
