/* func_02054a5c: a random number from `lower` up to, but not including,
 * `upper`. */
extern int func_02054aa8(void);

int func_02054a5c(int lower, int upper) {
    int range = upper - lower;
    int offset;
    if (range == 0) return lower;
    offset = func_02054aa8() % range;
    return offset + lower;
}
