#include "../game/ov002_board.h"

extern int Ov002_ScrollHandToCard(Ov002HandView *hand, int index);

Ov002BoardCard *Ov002_ScrollToHandCardEntry(Ov002HandView *hand, int index) {
    Ov002_ScrollHandToCard(hand, index);
    return &hand->cards[index - hand->first];
}
