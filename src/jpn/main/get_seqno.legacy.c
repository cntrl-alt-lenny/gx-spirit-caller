/* get_seqno: advance the 64-bit LCG state (state = mul * state + add)
 * and return the new high word. */
#include "../game/secure_session.h"

typedef struct {
    unsigned long long state, mul, add;
} Lcg;

extern Lcg gCpsRandom;

unsigned int get_seqno(void) {
    Lcg *g = &gCpsRandom;

    g->state = g->mul * g->state + g->add;
    return g->state >> 32;
}
