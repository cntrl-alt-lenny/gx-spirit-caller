typedef struct {
    unsigned char bytes[0xa0];
} Entry;

extern Entry data_ov000_021c9b38[];
extern void func_ov000_021acd34(Entry *p, int value);

void func_ov000_021b1a40(int mask, int value) {
    Entry *p = data_ov000_021c9b38;
    int i;

    for (i = 0; i < 2; p++, i++) {
        if (mask & (1 << i)) {
            func_ov000_021acd34(p, value);
        }
    }
}
