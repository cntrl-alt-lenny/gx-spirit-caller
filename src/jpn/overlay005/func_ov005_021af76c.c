typedef struct {
    unsigned int unk_00;
    unsigned int mode : 3;
    unsigned int unk_04 : 29;
} GlobalState;
extern GlobalState data_02104e6c;
extern const unsigned char data_ov005_021b1510[102][2];
extern char *func_0202c06c(int id);

const void *func_ov005_021af76c(unsigned char *p, unsigned int index)
{
    if (data_02104e6c.mode == 0) {
        switch (index) {
        case 0: return data_ov005_021b1510;
        case 1: return func_0202c06c(0xf7);
        case 2: return func_0202c06c(0xf9);
        case 3: return p + 0x8c;
        }
    } else {
        return func_0202c06c(index + 0xf7);
    }
    return 0;
}
