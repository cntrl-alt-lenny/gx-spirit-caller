typedef struct {
    char          _pad[0x41];
    unsigned char b_41;
} state_b41_t;

typedef struct {
    unsigned char unk_00[0x90];
    state_b41_t *unk_90;
} Ov004Work02293c34;

extern Ov004Work02293c34 *data_ov004_02293c34;

extern void func_02087ea0(state_b41_t **pp, unsigned char b);

void func_ov004_021f8bc8(unsigned char b) {
    func_02087ea0(&data_ov004_02293c34->unk_90, b);
}
