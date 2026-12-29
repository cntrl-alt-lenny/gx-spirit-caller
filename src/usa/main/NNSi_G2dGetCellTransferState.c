#include "../game/cell_transfer.h"

CellTransferState *NNSi_G2dGetCellTransferState(int handle) {
    return gG2dCellTransferStates + handle;
}
