#include "../game/ov002_field.h"

extern char gOv002_Duel_GraveCount[]; /* graveCount of player 0 */
extern int Ov002_CardWordsEqual(int *a, int *b);
extern int Ov002_RemoveGraveCardAt(int player, int graveIndex);

/* Searches from the end of the graveyard. Returns 0 if no card has the same word. */
int Ov002_RemoveLastGraveCardByWord(int player, int *word) {
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    u32 count = *(u32 *)(gOv002_Duel_GraveCount + offset);
    int index = count - 1;

    if (index >= 0) {
        Ov002Player *row = (Ov002Player *)((char *)&DUEL + offset);
        int *grave = (int *)row->grave;

        do {
            if (Ov002_CardWordsEqual(&grave[index], word) != 0) {
                return Ov002_RemoveGraveCardAt(player, index);
            }
            index--;
        } while (index >= 0);
    }
    return 0;
}
