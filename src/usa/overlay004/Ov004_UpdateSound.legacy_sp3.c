#include "ov004_wifi.h"

extern void NNS_SndMain(void);

void Ov004_UpdateSound(UiTask *task, void *arg) {
    NNS_SndMain();
}
