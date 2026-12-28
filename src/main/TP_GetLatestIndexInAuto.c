#include "game/touch_panel.h"

typedef struct {
    unsigned char pad00[4];
    TouchSample sample;
    unsigned short index;
} TouchInput;

extern TouchInput gTpWork;

unsigned int TP_GetLatestIndexInAuto(void) {
    return gTpWork.index;
}
