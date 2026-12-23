/* func_02022228: data[arg] = b; return 1; */

extern struct {
    char pad0[0x10b4];
    int handles[1];
} data_02197354;
int func_02022228(int idx, int b) {
    data_02197354.handles[idx] = b;
    return 1;
}
