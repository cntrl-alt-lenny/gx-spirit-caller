#include "../game/ov002_board.h"

Ov002BoardCard *Ov002_ScrollToHandCardEntry(Ov002HandView *hand, int index) {
    Ov002_ScrollHandToCard(hand, index);
    return &hand->cards[index - hand->first];
}
