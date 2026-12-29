#include "../game/texture_vram.h"

typedef struct {
    int cur;
    int end;
    int base;
} Data021a08e4;

extern Data021a08e4 gGfdFrmPlttVramState;

void NNS_GfdResetFrmPlttVramState(void) {
    gGfdFrmPlttVramState.cur = 0;
    gGfdFrmPlttVramState.end = gGfdFrmPlttVramState.base;
}
