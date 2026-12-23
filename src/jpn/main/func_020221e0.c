/* func_020221e0: u16 store at index — `data[arg] = b; return 1`. */

extern struct {
    char pad0[8];
    unsigned short values[32];
} data_02197354;
int func_020221e0(unsigned int idx, unsigned int v) {
    data_02197354.values[idx] = (unsigned short)v;
    return 1;
}
