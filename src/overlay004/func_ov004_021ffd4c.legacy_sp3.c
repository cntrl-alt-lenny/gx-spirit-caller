typedef struct {
    char pad[0x34];
    unsigned short flags;
} Data_02293c94;

extern Data_02293c94 *data_ov004_02293c94;

int func_ov004_021ffd4c(int mask) {
    return mask == (mask & data_ov004_02293c94->flags);
}
