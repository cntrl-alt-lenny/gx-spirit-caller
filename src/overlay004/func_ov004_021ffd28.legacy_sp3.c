typedef unsigned short u16;

struct State021ffd28 {
    char pad_00[0x36];
    u16 flags;
};

extern struct State021ffd28 *data_ov004_02293c94;

int func_ov004_021ffd28(int mask) {
    return mask == (mask & data_ov004_02293c94->flags);
}
