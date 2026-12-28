typedef struct CellTransferState {
    int words[9];
    int requested;
    int unk28, unk2c;
} CellTransferState;

extern CellTransferState *gG2dCellTransferStates;

CellTransferState *NNSi_G2dGetCellTransferState(int idx) {
    return gG2dCellTransferStates + idx;
}
