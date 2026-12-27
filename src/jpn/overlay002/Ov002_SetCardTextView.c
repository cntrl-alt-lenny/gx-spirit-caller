#include "../game/ov002_view.h"

extern int gDepthBufferW;
extern int gManualSort;

extern void Ov002_SetDuelStatusVisible(Ov002DuelStatus *status, int visible);
extern void Ov002_SetCardTextVisible(Ov002CardText *view, int visible);

void Ov002_SetCardTextView(int showText) {
    data_ov002_022d0e4c.cardText = showText;
    if (showText != 0) {
        Ov002_SetDuelStatusVisible(&data_ov002_022d1a18, 0);
        Ov002_SetCardTextVisible(&data_ov002_022d1a84, 1);
        gManualSort = 1;
        gDepthBufferW = 0;
    } else {
        Ov002_SetCardTextVisible(&data_ov002_022d1a84, 0);
        Ov002_SetDuelStatusVisible(&data_ov002_022d1a18, 1);
        gManualSort = 1;
        gDepthBufferW = 1;
    }
}
