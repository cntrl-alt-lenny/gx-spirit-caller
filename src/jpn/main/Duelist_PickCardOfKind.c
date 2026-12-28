#include "../game/card_tables.h"

/* If the chosen list is empty, try the next kind. A negative one ends the list. */
typedef unsigned long long u64;
typedef struct {
    u64 state;
    u64 multiplier;
    u64 increment;
} RandomState;

extern RandomState gRandom;
struct SavedSystem;
extern struct SavedSystem *GetSystemWork(void);
extern int Duelist_GetPerson(int duelist);

static inline unsigned int randomIndex(RandomState *rng, unsigned int limit) {
    u64 state = rng->multiplier * rng->state + rng->increment;

    rng->state = state;
    if (limit == 0) {
        return (unsigned int)(state >> 32);
    }
    return (unsigned int)(((state >> 32) * limit) >> 32);
}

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
