typedef struct {
    unsigned short x;
    unsigned short y;
} Pair;

typedef struct {
    char pad0[0x28];
    Pair unk28;
    Pair unk2c;
    char pad30[8];
    unsigned char unk38_0 : 1;
} Data_02293c94;

extern Data_02293c94 *data_ov004_02293c94;

int func_ov004_021ffae8(Pair *out) {
    if (!data_ov004_02293c94->unk38_0) {
        *out = data_ov004_02293c94->unk2c;
        return 0;
    }
    *out = data_ov004_02293c94->unk28;
    return 1;
}
