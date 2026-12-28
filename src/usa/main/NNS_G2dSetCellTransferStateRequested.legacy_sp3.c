typedef struct CellTransferState {
    int words[9];
    int requested;
    int unk28, unk2c;
} CellTransferState;

extern CellTransferState *NNSi_G2dGetCellTransferState(int idx);

void NNS_G2dSetCellTransferStateRequested(int handle, int a1, int a2) {
    CellTransferState *p = NNSi_G2dGetCellTransferState(handle);

    p->requested = -1;
    p->unk28 = a1;
    p->unk2c = a2;
}
