#include "../game/ov002_effect_steps.h"

typedef struct {
    u32 graveCount;
    char pad4[0x864];
} Counts;

extern Counts data_ov002_022cf0a0[];
extern int Card_HasSameName(int first, int second);
extern int func_ov002_021ca310(int, int);

void Ov002_ListCardsForEitherNamedGraveSummon(int player, int effectId, int unusedFilter) {
    u32 side = player;
    u32 idOrPlayer = effectId;
    int ids[2];
    u32 i;
    int j;
    Ov002CardWord *e;
    char *base;
    int id;

    switch (idOrPlayer) {
    case CHIMERA_THE_FLYING_MYTHICAL_BEAST:
        ids[0] = GAZELLE_THE_KING_OF_MYTHICAL_BEASTS;
        ids[1] = BERFOMET;
        break;
    case MIRACLE_RESTORING:
        ids[0] = DARK_MAGICIAN;
        ids[1] = BUSTER_BLADER;
        break;
    }
    i = 0;
    idOrPlayer = side & 1;
    if (i >= data_ov002_022cf0a0[idOrPlayer].graveCount) {
        return;
    }
    base = ((char *)&DUEL) + idOrPlayer * (int)sizeof(Ov002Player);
    e = (Ov002CardWord *)(base + 0x418);
    do {
        for (j = 0; j < 2; j++) {
            id = ids[j];
            if (Card_HasSameName(e->id, id) != 0 && func_ov002_021ca310(side, id) != 0) {
                Ov002_AddToCardList(side, GRAVE, i);
                break;
            }
        }
        i++;
        e++;
    } while (i < *(u32 *)(base + 0x14));
}
