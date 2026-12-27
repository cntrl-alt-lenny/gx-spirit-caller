#include "../game/ov002_board.h"

typedef struct { int x, y; } Point;
extern struct { int pad, side; } data_ov002_022cd65c;
extern char data_ov002_022d1330[];
extern void Ov002_FinishCardMove(Ov002BoardCard *card);
extern void Ov002_GetBoardPosition(Point *out, char *board, int player, int area, int index);

void Ov002_UpdateBoardCard(Ov002BoardCard *card) {
    Point destination, position, out, out0;

    if (card->active == 0) {
        return;
    }
    if (card->moveTicks == CARD_MOVE_TICKS) {
        if (((((((card->location.player == (data_ov002_022cd65c.side ^ 1)) * 2 -
                card->location.battlePosition) & 3) << 3) - card->angle) & 31) == 16) {
            card->extraRotation = 1;
        }
        card->moveTicks--;
        return;
    }
    if (card->moveTicks != 0) {
        int angle;
        if (card->flip != (card->location.faceUp << 3)) {
            card->flip = (card->flip + 1) & 15;
        }
        angle = (((card->location.player == (data_ov002_022cd65c.side ^ 1)) * 2 -
                card->location.battlePosition) & 3) << 3;
        if (card->angle != angle) {
            if (((angle - card->angle) & 31) <= 16) {
                card->angle = (card->angle + 1 + card->extraRotation) & 31;
            } else {
                card->angle = (card->angle - 1 - card->extraRotation) & 31;
            }
        }
        Ov002_GetBoardPosition(&out, data_ov002_022d1330, card->location.player,
                card->location.area, card->location.index);
        destination = out;
        card->x = destination.x + card->moveTicks * (card->x - destination.x) / (card->moveTicks +
                1);
        card->y = destination.y + card->moveTicks * (card->y - destination.y) / (card->moveTicks +
                1);
        card->moveTicks--;
        if (card->moveTicks == 0) {
            Ov002_FinishCardMove(card);
        }
    } else {
        card->flip = card->location.faceUp << 3;
        card->angle = (((card->location.player == (data_ov002_022cd65c.side ^ 1)) * 2 -
                card->location.battlePosition) & 3) << 3;
        Ov002_GetBoardPosition(&out0, data_ov002_022d1330, card->location.player,
                card->location.area, card->location.index);
        position = out0;
        card->x = position.x;
        card->y = position.y;
        if (card->flashTicks != 0) {
            card->flashTicks--;
        }
    }
}
