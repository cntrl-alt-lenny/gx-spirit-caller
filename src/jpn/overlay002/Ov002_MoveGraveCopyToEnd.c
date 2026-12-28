#include "../game/ov002_duel.h"

/* A card word as Ov002_SwapCardWords takes it. */
typedef struct { int value; } Word;
typedef struct { u32 count; char pad4[0x864]; } GraveCount;

#define PLAYER_AT(offset) ((Ov002Player *)((char *)&gOv002_Duel + (offset)))

extern GraveCount gOv002_Duel_GraveCount[]; /* graveCount of player 0 */
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void Ov002_SwapCardWords(Word *a, Word *b);

/* Moves the card with this copy number to the end of the player's Grave. Those above it move
 * down one. */
void Ov002_MoveGraveCopyToEnd(int player, int copy) {
    Ov002CardWord *card;
    int i;
    Ov002Player *row;
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    u32 count = gOv002_Duel_GraveCount[player & 1].count;

    i = count - 1;
    if (i >= 0) {
        row = &gOv002_Duel.players[player & 1];
        card = &row->grave[i];
        do {
            if (copy == card->index * 2 + card->player) {
                /* The entry just past the Grave holds the card while the others move. */
                Ov002_SwapCardWords((Word *)((Ov002Player *)((char *)&gOv002_Duel + offset))->grave + i,
                        (Word *)((Ov002Player *)((char *)&gOv002_Duel + offset))->grave + count);
                if ((u32)i < *(u32 *)((char *)gOv002_Duel_GraveCount + offset)) {
                    do {
                        Ov002_CopyCardWord(&row->grave[i], &PLAYER_AT((u32)offset)->grave[i + 1]);
                        i++;
                    } while ((u32)i < PLAYER_AT((u32)offset)->graveCount);
                }
                return;
            }
            card--;
            i--;
        } while (i >= 0);
    }
}
