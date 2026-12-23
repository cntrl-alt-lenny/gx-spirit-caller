/* func_02054ad0: a random number from `lower` up to, but not including,
 * `upper`. */
extern int func_02054b1c(void);

int func_02054ad0(int lower, int upper) {
    int range = upper - lower;
    int offset;
    if (range == 0) return lower;
    offset = func_02054b1c() % range;
    return offset + lower;
}
