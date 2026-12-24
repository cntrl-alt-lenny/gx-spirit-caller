#include "../game/ov016_core.h"

/* Below 0 if a comes before b: who was met last is the first one. */
int Ov016_CompareFriends(Friend *a, Friend *b) {
    return b->lastMet - a->lastMet;
}
