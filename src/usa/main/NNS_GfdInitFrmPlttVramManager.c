#include "../game/vram_callbacks.h"
#include "../game/palette_heap.h"
#include "../game/texture_vram.h"

void NNS_GfdInitFrmPlttVramManager(int size, int flag) {
    gGfdFrmPlttVramState.size = size;
    NNS_GfdResetFrmPlttVramState();
    if (flag != 0) {
        gGfdPlttVramAlloc = NNS_GfdAllocFrmPlttVram;
        gGfdFreePlttVram = NNS_GfdFreeFrmPlttVram;
    }
}
