typedef struct {
    char unk_00[0x8];
    unsigned char codes[4][3];
    unsigned char index;
} Unk02293bbc;

extern Unk02293bbc *data_ov004_02293bbc;
extern void func_02094688(const void *src, void *dst, int size);
extern int func_020ace00(const unsigned char *s);

int func_ov004_021ef2f0(int limit)
{
    unsigned char buf[4];
    unsigned char *code;
    int i;

    code = data_ov004_02293bbc->codes[data_ov004_02293bbc->index];
    if (code[0] != 0 && code[0] != ' ') {
        return 1;
    }
    func_02094688(code, buf, 3);
    buf[3] = 0;
    for (i = 0; i < 3; i++) {
        if (buf[i] != 0) {
            break;
        }
        buf[i] = ' ';
    }
    return func_020ace00(buf) >= limit;
}
