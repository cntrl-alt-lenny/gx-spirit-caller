typedef struct {
    unsigned int low : 4;
    unsigned int rest : 28;
} Flags_02293b38;

extern Flags_02293b38 data_ov004_02293b38;

unsigned int func_ov004_021e78b8(void) {
    return data_ov004_02293b38.low;
}
