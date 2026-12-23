typedef struct {
    unsigned char unk_000[0xa90];
    unsigned char unk_a90;
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;
extern int func_ov004_021fc2ac(void);
extern int func_ov004_021fb8f8(void);

int func_ov004_021fcfe0(void)
{
    if (func_ov004_021fc2ac() != 1) {
        return 0;
    }
    func_ov004_021fb8f8();
    data_ov004_02293c6c->unk_a90 = 1;
    return 1;
}
