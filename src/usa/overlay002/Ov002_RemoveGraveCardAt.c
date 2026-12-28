#include "../game/ov002_duel.h"

extern char gOv002_Duel_GraveCount[]; /* graveCount of player 0 */
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);

/* Takes one card out of the grave and closes the gap. Returns 0 if there is no such card. */
int Ov002_RemoveGraveCardAt(int player, int graveIndex) {
    Ov002CardWord *cards;
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    u32 count = *(u32 *)(gOv002_Duel_GraveCount + offset);

    if ((u32)graveIndex >= count) {
        goto none;
    }
    count--;
    *(u32 *)(gOv002_Duel_GraveCount + offset) = count;
    if ((u32)graveIndex >= count) {
        goto done;
    }
    cards = ((Ov002Player *)((char *)&gOv002_Duel + offset))->grave;
    do {
        Ov002_CopyCardWord(&cards[graveIndex], &cards[graveIndex + 1]);
        graveIndex++;
    } while ((u32)graveIndex < ((Ov002Player *)((char *)&gOv002_Duel + offset))->graveCount);
done:
    return 1;
none:
    return 0;
}
