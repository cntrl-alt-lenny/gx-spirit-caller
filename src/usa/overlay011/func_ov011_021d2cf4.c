typedef unsigned int u32;
typedef unsigned long long u64;
typedef struct { u32 value:4; u32 rest:28; } entry_t;
typedef struct { entry_t *data; u32 pad[2]; u32 flags:16; u32 width:16; } state_t;
typedef struct { u64 state, mult, add; } RandomState;
extern RandomState data_02102b84;
extern state_t data_ov011_021d472c;
extern u32 func_ov011_021d1ff8(state_t *p, u32 x, u32 y);
extern void func_ov011_021d2028(int *obj, u32 *out_high, u32 *out_low);
static inline u32 random_value(RandomState *rng, u32 max) {
    rng->state = rng->mult * rng->state + rng->add;
    return max == 0 ? (u32)(rng->state >> 32) : (u32)(((rng->state >> 32) * max) >> 32);
}
void func_ov011_021d2cf4(u32 *out_x, u32 *out_y) {
    u32 width, height;
    u32 x, y;
    func_ov011_021d2028((int *)&data_ov011_021d472c, &width, &height);
    for (;;) {
        x = random_value(&data_02102b84, width - 4);
        y = random_value(&data_02102b84, height - 4);
        if (func_ov011_021d1ff8(&data_ov011_021d472c,x+2,y+2)) continue;
        if (func_ov011_021d1ff8(&data_ov011_021d472c,x+3,y+2)) continue;
        if (func_ov011_021d1ff8(&data_ov011_021d472c,x+1,y+2)) continue;
        if (func_ov011_021d1ff8(&data_ov011_021d472c,x+2,y+3)) continue;
        if (func_ov011_021d1ff8(&data_ov011_021d472c,x+2,y+1)) continue;
        break;
    }
    *out_x = x + 2;
    *out_y = y + 2;
}
