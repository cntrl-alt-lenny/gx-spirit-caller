#include "../game/ov002_field.h"

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);

void Ov002_AddToExtraDeck(int player, const Ov002CardWord *card) {
    Ov002_CopyCardWord(&DUEL.players[player & 1].extra[DUEL.players[player & 1].extraCount], card);
    DUEL.players[player & 1].extraCount++;
}
