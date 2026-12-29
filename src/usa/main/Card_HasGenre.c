#include "../game/card_properties.h"

extern void Card_ReadGenres(int card, int *genres);

int Card_HasGenre(int card, int genre) {
    unsigned int genres[2];
    int word;

    Card_ReadGenres(card, (int *)genres);
    word = genre / 32;
    return (genres[word] >> (genre & 0x1f)) & 1;
}
