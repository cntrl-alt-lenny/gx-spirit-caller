typedef struct {
    unsigned char pad0[9];
    unsigned char unk9;
    unsigned char padA[2];
} Entry;

typedef struct {
    Entry entries[2];
} Work;

extern Work *data_ov004_02293c80;

int func_ov004_021fed24(int which) {
    Entry *e;
    if (which == 1) {
        e = &data_ov004_02293c80->entries[0];
    } else {
        e = &data_ov004_02293c80->entries[1];
    }
    return e->unk9;
}
