#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"

/* Takes one card out of the grave and closes the gap. Returns 0 if there is no such card. */
int Ov002_RemoveGraveCardAt(int player, int graveIndex) {
    Ov002CardWord *cards;
    int offset = (player & 1) * (int)sizeof(Ov002Player);
    u32 count = gOv002_Duel.players[player & 1].graveCount;

    if ((u32)graveIndex < count) {
        count--;
        gOv002_Duel.players[player & 1].graveCount = count;
        if ((u32)graveIndex < count) {
            cards = ((Ov002Player *)((char *)&gOv002_Duel + offset))->grave;
            do {
                Ov002_CopyCardWord(&cards[graveIndex], &cards[graveIndex + 1]);
                graveIndex++;
            } while ((u32)graveIndex < ((Ov002Player *)((char *)&gOv002_Duel + offset))->graveCount);
        }
        return 1;
    }
    return 0;
}
