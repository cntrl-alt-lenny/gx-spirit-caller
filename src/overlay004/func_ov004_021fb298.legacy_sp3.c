typedef struct {
    unsigned short unk_0;
    unsigned short mask;
} Ov004State;

extern Ov004State *data_ov004_02293c48;
extern int func_020a1d44(unsigned int x);

int func_ov004_021fb298(void) {
    unsigned short i;

    if (data_ov004_02293c48->mask == 0) {
        return 0;
    }
    for (i = 1; i < 16; i++) {
        if (data_ov004_02293c48->mask & (1 << i)) {
            if (func_020a1d44(i) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
