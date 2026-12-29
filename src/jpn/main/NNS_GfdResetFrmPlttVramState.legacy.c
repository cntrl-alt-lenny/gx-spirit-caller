#include "../game/palette_heap.h"
#include "../game/texture_vram.h"

void NNS_GfdResetFrmPlttVramState(void) {
    gGfdFrmPlttVramState.cur = 0;
    gGfdFrmPlttVramState.end = gGfdFrmPlttVramState.size;
}
