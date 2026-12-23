typedef struct {
    char pad_00[0x1b];
    signed char unk_1b;
} Ov004State_02293c44;

extern Ov004State_02293c44 *data_ov004_02293c44;

int func_ov004_021fa838(void) {
    return data_ov004_02293c44->unk_1b;
}
