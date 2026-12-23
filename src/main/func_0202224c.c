/* func_0202224c: signed s16 lookup table[arg]. */

extern struct {
    char pad0[8];
    short values[32];
} data_02197434;
int func_0202224c(int idx) {
    return data_02197434.values[idx];
}
