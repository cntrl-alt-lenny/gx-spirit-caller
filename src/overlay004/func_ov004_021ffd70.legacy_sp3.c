typedef struct {
    char pad_00[0x32];
    unsigned short flags;
} Unk02293c94;

extern Unk02293c94 *data_ov004_02293c94;

int func_ov004_021ffd70(int mask) {
    return mask == (mask & data_ov004_02293c94->flags);
}
