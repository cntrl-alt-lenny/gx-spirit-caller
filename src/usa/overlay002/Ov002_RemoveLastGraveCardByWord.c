#include "../game/ov002_player_fields.h"
#include "../game/ov002_field.h"
#include "../game/ov002_piles.h"

/* Searches from the end of the graveyard. Returns 0 if no card has the same word. */
int Ov002_RemoveLastGraveCardByWord(int player, Ov002CardWord *word) {
    int index = gOv002_Duel_GraveCount[player & 1].value - 1;

    if (index >= 0) {
        Ov002CardWord *grave = DUEL.players[player & 1].grave;

        do {
            if (Ov002_CardWordsEqual(&grave[index], word) != 0) {
                return Ov002_RemoveGraveCardAt(player, index);
            }
            index--;
        } while (index >= 0);
    }
    return 0;
}
