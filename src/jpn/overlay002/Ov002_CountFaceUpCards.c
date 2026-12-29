#include "../game/ov002_field_counts.h"

int Ov002_CountFaceUpCards(int cardId) {
    return Ov002_CountFaceUpCardsOfExcept(0, cardId, -1) +
            Ov002_CountFaceUpCardsOfExcept(1, cardId, -1);
}
