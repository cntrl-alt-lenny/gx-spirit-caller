#include "../game/ov021_core.h"

extern int Ov009_RunPasswordScene(void);  /* the password scene of overlay 9 */
extern void Overlay_Request(int overlay, int secondOverlay, int scene);   /* the next scene */

/* Runs the current step. Returns 1 when the credits are over and no other scene follows. */
int Ov021_RunCreditsScene(void) {
    Ov021Step step = gOv021_CreditsSteps[gOv021_Credits.step];

    if (step != 0) {
        if (step() != 0) {
            gOv021_Credits.unk4 = 0;
        }
        return 0;
    }
    if (gSharedState.creditsByPassword == 0) {
        return 1;
    }
    Overlay_Request(9, -1, (int)Ov009_RunPasswordScene);
    return 0;
}
