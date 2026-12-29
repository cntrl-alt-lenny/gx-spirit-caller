#include "../game/cell_transfer.h"
#include "../game/cell_animation.h"

extern CellTransferState *NNSi_G2dGetCellTransferState(int handle);

void NNS_G2dSetCellTransferStateRequested(int handle, int source, int size) {
    CellTransferState *state = NNSi_G2dGetCellTransferState(handle);

    state->requested = -1;
    state->source = source;
    state->size = size;
}
