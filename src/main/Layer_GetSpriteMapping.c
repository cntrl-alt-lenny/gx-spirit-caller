/* Layer_GetSpriteMapping: sparse getter. case 4 -> return g.f_0; case 9 -> return g.f_4;
 * default 0. data_02191e30 is 8 bytes = two ints. */

typedef struct {
    int f_0;
    int f_4;
} pair_02191e30;

extern pair_02191e30 data_02191e30;

int Layer_GetSpriteMapping(int sel) {
    switch (sel) {
    case 4: return data_02191e30.f_0;
    case 9: return data_02191e30.f_4;
    }
    return 0;
}
