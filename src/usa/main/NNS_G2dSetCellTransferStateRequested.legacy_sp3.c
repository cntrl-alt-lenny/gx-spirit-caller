#include "../game/cell_animation.h"

typedef struct CellTransferState {
    int unk00[9];
    int requested;
    int source; /* Cell bank src value, copied without rebasing. */
    int size;
} CellTransferState;

extern CellTransferState *NNSi_G2dGetCellTransferState(int handle);

void NNS_G2dSetCellTransferStateRequested(int handle, int source, int size) {
    CellTransferState *state = NNSi_G2dGetCellTransferState(handle);

    state->requested = -1;
    state->source = source;
    state->size = size;
}
