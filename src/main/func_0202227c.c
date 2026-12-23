/* func_0202227c: data[arg] = b; return 1; */

extern struct {
    char pad0[0x10b4];
    int handles[1];
} data_02197434;
int func_0202227c(int idx, int b) {
    data_02197434.handles[idx] = b;
    return 1;
}
