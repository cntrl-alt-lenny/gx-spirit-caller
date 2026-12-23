/* func_02070f54: advance the 64-bit LCG state (state = mul * state + add)
 * and return the new high word. */
typedef struct { unsigned long long state, mul, add; } Lcg;
extern Lcg data_0219ee5c;
unsigned int func_02070f54(void) {
    Lcg *g = &data_0219ee5c;
    g->state = g->mul * g->state + g->add;
    return g->state >> 32;
}
