#include "../game/ov002_board.h"

typedef struct {
    char         pad0[0x20];
    int          dirty;
} CardInfo;

typedef struct {
    char           pad0[0xec];
    unsigned short cardId;
} Cursor;

typedef struct {
    char         pad0[0x618];
    int          unk618;
    int          unk61C;
} Board;

extern CardInfo data_ov002_022d1968;
extern Cursor data_ov002_022d1830;
extern Board data_ov002_022d1330;

void Ov002_FinishCardMove(Ov002BoardCard *card) {
    card->moveTicks = 0;
    data_ov002_022d1968.dirty = 1;
    data_ov002_022d1830.cardId = (unsigned short)0xffffu;
    data_ov002_022d1330.unk618 = -1;
    data_ov002_022d1330.unk61C = -1;
}
