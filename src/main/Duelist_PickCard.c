#include "game/scene_random.h"
#include "game/duelist.h"

/* A card of the person's first gift list in 5 of 101 cases, of the second in 25, else of the
 * third. */
int Duelist_PickCard(int duelist) {
    int roll;
    int kind = 2;

    roll = Random_Below(101);
    if (roll < 5) {
        kind = 0;
    } else if (roll < 30) {
        kind = 1;
    }
    return Duelist_PickCardOfKind(duelist, kind);
}
