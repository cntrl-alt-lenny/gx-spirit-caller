#include "../game/ov002_view.h"
struct Ov002BoardEntries;
#include "../game/ov002_board.h"

typedef struct { int x, y; } Point;
extern struct { int mode, player; } gOv002_DuelInfo;
extern Ov002BoardView gOv002_BoardView;
extern void Ov002_FinishCardMove(Ov002BoardCard *card);
extern void Ov002_GetBoardPosition(Point *out, struct Ov002BoardEntries *board, int player, int area, int index);

void Ov002_InitBoardCard(Ov002BoardCard *card, int cardId, Ov002BoardLocation *location) {
    Point point;
    Point out;

    card->active = 1;
    card->cardId = cardId;
    card->location = *location;
    Ov002_FinishCardMove(card);
    card->flip = card->location.faceUp << 3;
    card->angle = ((((card->location.player == (gOv002_DuelInfo.player ^ 1)) * 2 -
            card->location.battlePosition) & 3) << 3);
    Ov002_GetBoardPosition(&out, &gOv002_BoardView.entries, card->location.player, card->location.area,
            card->location.index);
    point = out;
    card->x = point.x;
    card->y = point.y;
    card->flashTicks = 0;
}
