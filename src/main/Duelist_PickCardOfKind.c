#include "game/scene_random.h"
#include "game/duelist.h"
#include "game/system_calls.h"
#include "game/card_tables.h"

static inline unsigned int randomIndex(SceneRandom *rng, unsigned int limit) {
    unsigned long long state = rng->multiplier * rng->seed + rng->increment;

    rng->seed = state;
    if (limit == 0) {
        return (unsigned int)(state >> 32);
    }
    return (unsigned int)(((state >> 32) * limit) >> 32);
}

/* A card from gift list `kind` (0 to 2) of the duelist's person. An empty list passes on to the
 * next kind. -1 ends a list. */
int Duelist_PickCardOfKind(int duelist, int kind) {
    unsigned int count;
    const short *list;

    GetSystemWork();
    count = 0;
    do {
        switch (kind) {
        case 0:
            list = gDuelistGiftCards[Duelist_GetPerson(duelist)].tiers[0];
            break;
        case 1:
            list = gDuelistGiftCards[Duelist_GetPerson(duelist)].tiers[1];
            break;
        case 2:
            list = gDuelistGiftCards[Duelist_GetPerson(duelist)].tiers[2];
            break;
        }
        while (list[count] != -1) {
            count++;
        }
        if (count == 0) {
            kind++;
        }
    } while (count == 0);
    if (count == 1) {
        return list[0];
    }
    return list[randomIndex(&gRandom, count)];
}
