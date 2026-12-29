#include "../game/vram_callbacks.h"
#include "../game/texture_allocation.h"
#include "../game/texture_vram.h"

void NNS_GfdInitFrmTexVramManager(unsigned int slots, int callbacks) {
    if (slots <= 2) {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 2, 0, 1);
    } else {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 0, 2, 1);
    }
    gGfdTexVramSlotCount = slots;
    NNS_GfdResetFrmTexVramState();
    if (callbacks) {
        gNNS_GfdTexVramAllocFunc = NNS_GfdAllocFrmTexVram;
        gGfdFreeTexVramFunc = NNS_GfdFreeFrmTexVram;
    }
}
