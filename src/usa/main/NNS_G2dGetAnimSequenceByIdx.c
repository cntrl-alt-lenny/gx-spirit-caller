#include "../game/scene2d.h"

void *NNS_G2dGetAnimSequenceByIdx(AnimationBank *bank, unsigned int index) {
    if (bank->count > index) {
        return bank->sequences + index;
    }
    return 0;
}
