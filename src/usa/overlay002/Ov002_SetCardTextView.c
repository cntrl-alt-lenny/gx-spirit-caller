#include "../game/ov002_view.h"

extern int gDepthBufferW;
extern int gManualSort;

extern void Ov002_SetDuelStatusVisible(Ov002DuelStatus *status, int visible);
extern void Ov002_SetCardTextVisible(Ov002CardText *view, int visible);

void Ov002_SetCardTextView(int showText) {
    gOv002_DuelScene.cardText = showText;
    if (showText != 0) {
        Ov002_SetDuelStatusVisible(&gOv002_DuelStatus, 0);
        Ov002_SetCardTextVisible(&gOv002_CardTextView, 1);
        gManualSort = 1;
        gDepthBufferW = 0;
    } else {
        Ov002_SetCardTextVisible(&gOv002_CardTextView, 0);
        Ov002_SetDuelStatusVisible(&gOv002_DuelStatus, 1);
        gManualSort = 1;
        gDepthBufferW = 1;
    }
}
