#include "../game/ov002_field.h"

extern int Ov002_CardWordsEqual(Ov002CardWord *a, Ov002CardWord *b);

/* Position, counted from 1, of this exact card word in the player's Graveyard; 0 if not there. */
int Ov002_GetGravePositionByWord(int player, Ov002CardWord *card) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
        if (Ov002_CardWordsEqual(&DUEL.players[player & 1].grave[i], card) != 0) {
            return i + 1;
        }
    }
    return 0;
}
