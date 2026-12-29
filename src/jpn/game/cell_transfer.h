#ifndef GAME_CELL_TRANSFER_H_
#define GAME_CELL_TRANSFER_H_

typedef struct CellTransferState {
    int unk00[9];
    int requested;
    int source; /* Cell bank src value, copied without rebasing. */
    int size;
} CellTransferState;

extern struct CellTransferState *gG2dCellTransferStates;

#endif /* GAME_CELL_TRANSFER_H_ */
