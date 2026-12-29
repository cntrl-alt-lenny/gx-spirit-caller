#include "../game/model_resources.h"

extern volatile int gNNS_G3dGeIsSendingDL;

void NNS_G3dGeWaitSendDL(void) {
    while (gNNS_G3dGeIsSendingDL != 0) { }
}
