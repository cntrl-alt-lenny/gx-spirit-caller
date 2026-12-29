#include "../game/touch_panel.h"

typedef struct {
    void (*callback)(int, int, int);
    TouchSample sample;
    unsigned short index;
} TouchInput;

extern TouchInput gTpWork;

unsigned int TP_GetLatestIndexInAuto(void) {
    return gTpWork.index;
}
