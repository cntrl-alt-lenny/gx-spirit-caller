typedef struct {
    char                  _pad[0x5c];
    volatile unsigned int seed_lo;
    volatile unsigned int seed_hi;
} rng_02038908_t;

extern rng_02038908_t gSound;

unsigned int Sound_GetRandomValue(void) {
    unsigned int t = (gSound.seed_hi << 31) | (gSound.seed_lo >> 1);

    gSound.seed_hi = gSound.seed_hi + (gSound.seed_hi + (gSound.seed_lo & 1));
    t ^= gSound.seed_lo << 12;
    t ^= t >> 20;
    gSound.seed_lo = t;
    return gSound.seed_lo;
}
