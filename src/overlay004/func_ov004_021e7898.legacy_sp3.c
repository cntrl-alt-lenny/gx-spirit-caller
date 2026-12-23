typedef struct {
    unsigned int low : 4;
    unsigned int flags : 28;
} Data02293b38;

extern Data02293b38 data_ov004_02293b38;

int func_ov004_021e7898(unsigned int mask) {
    return (data_ov004_02293b38.flags & mask) != 0;
}
