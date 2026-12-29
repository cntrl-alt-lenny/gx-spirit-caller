#include "../game/scene.h"
#include "../game/ov010_core.h"

/* "Duel puzzle" in the table of scenes; main also comes back to it after the duel. */
int Ov010_RunPuzzleScene(void) {
    return Ov010_RunSteps(gOv010_PuzzleSteps);
}
