typedef struct CellTransferState {
    int unk00[9];
    int requested;
    int source; /* Cell bank src value, copied without rebasing. */
    int size;
} CellTransferState;

extern CellTransferState *gG2dCellTransferStates;

CellTransferState *NNSi_G2dGetCellTransferState(int handle) {
    return gG2dCellTransferStates + handle;
}
