#include "game/ov002_field_counts.h"

/* No slot is left out (-1). */
int Ov002_CountFaceUpCardsOf(int player, int id) {
    return Ov002_CountFaceUpCardsOfExcept(player, id, -1);
}
