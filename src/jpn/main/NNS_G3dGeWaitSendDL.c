#include "../game/geometry_state.h"
#include "../game/model_resources.h"

void NNS_G3dGeWaitSendDL(void) {
    while (gNNS_G3dGeIsSendingDL != 0) { }
}
