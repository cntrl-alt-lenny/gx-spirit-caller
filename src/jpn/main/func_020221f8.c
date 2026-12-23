/* func_020221f8: signed s16 lookup table[arg]. */

extern struct {
    char pad0[8];
    short values[32];
} data_02197354;
int func_020221f8(int idx) {
    return data_02197354.values[idx];
}
