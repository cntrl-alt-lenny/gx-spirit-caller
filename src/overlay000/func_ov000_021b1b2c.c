typedef struct {
    unsigned char bytes[0xa0];
} Entry;

extern Entry data_ov000_021c9c18[];
extern void func_ov000_021ace14(Entry *p, int value);

void func_ov000_021b1b2c(int mask, int value) {
    Entry *p = data_ov000_021c9c18;
    int i;

    for (i = 0; i < 2; p++, i++) {
        if (mask & (1 << i)) {
            func_ov000_021ace14(p, value);
        }
    }
}
