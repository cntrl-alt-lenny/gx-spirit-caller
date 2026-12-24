/* USA: panelSlide is at 0x0220b308, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_ClosePanel(int player) {
    int *slides = gOv004_Scene.panelSlide;
    ConnectScene *scene = &gOv004_Scene;

    if (slides[player] <= 0) {
        return;
    }
    scene->panelSlide[player] = -scene->panelSlide[player];
}
