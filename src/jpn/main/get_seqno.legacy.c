/* get_seqno: advance the 64-bit LCG state (state = mul * state + add)
 * and return the new high word. */
#include "../game/cps_random.h"
#include "../game/secure_session.h"

unsigned int get_seqno(void) {
    CpsRandom *g = &gCpsRandom;

    g->state = g->multiplier * g->state + g->increment;
    return g->state >> 32;
}
