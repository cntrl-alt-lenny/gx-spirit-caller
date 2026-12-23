#include "../game/ov002_duel.h"

typedef struct { unsigned short id; unsigned short side:1; } Card;

extern int func_ov002_02291050(Card *card);
extern int func_0202e2bc(int unused0);
int func_ov002_02291c00(Card *card) {
    unsigned int i;
    if (func_ov002_02291050(card) == 0) return 0;
    i = 0;
    if (i < data_ov002_022cf08c.players[card->side & 1].handCount) {
        do {
            Ov002CardWord *entry = &data_ov002_022cf08c.players[card->side & 1].hand[i];
            if (func_0202e2bc(entry->id) != 0) return 1;
            i++;
        } while (i < data_ov002_022cf08c.players[card->side & 1].handCount);
    }
    return 0;
}
