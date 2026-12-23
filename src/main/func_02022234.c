/* func_02022234: u16 store at index — `data[arg] = b; return 1`. */

extern struct {
    char pad0[8];
    unsigned short values[32];
} data_02197434;
int func_02022234(unsigned int idx, unsigned int v) {
    data_02197434.values[idx] = (unsigned short)v;
    return 1;
}
