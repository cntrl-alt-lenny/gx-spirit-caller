/* func_020069d8: branch on first field, call FS_SetDefaultDMA, then func_02038b44 on second field. */

typedef struct {
    int  v;
    int  w;
} pair_020c3e84_t;

extern pair_020c3e84_t data_020c3da4[];
extern void FS_SetDefaultDMA(int x);
extern void func_02038b44(unsigned int x);

void func_020069d8(int i) {
    if (data_020c3da4[i].w == 1) {
        FS_SetDefaultDMA(-1);
    } else {
        FS_SetDefaultDMA(2);
    }
    func_02038b44(data_020c3da4[i].v);
}
