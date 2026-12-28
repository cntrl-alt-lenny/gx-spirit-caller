/* Gs_GetRandomInRange: a random number from `lower` up to, but not including,
 * `upper`. */
extern int Gs_NextRandom(void);

int Gs_GetRandomInRange(int lower, int upper) {
    int range = upper - lower;
    int offset;
    if (range == 0) return lower;
    offset = Gs_NextRandom() % range;
    return offset + lower;
}
