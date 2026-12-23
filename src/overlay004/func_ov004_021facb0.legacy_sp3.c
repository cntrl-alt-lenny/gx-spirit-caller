typedef struct {
    unsigned char data[0x1e];
} Entry;

typedef struct {
    unsigned short unk0;
    unsigned short flags;
    unsigned char unk4[0xa];
    Entry entries[1];
} Work;

extern Work *data_ov004_02293c48;

Entry *func_ov004_021facb0(int index) {
    Work *work = data_ov004_02293c48;

    if (work->flags & (1 << index)) {
        return &work->entries[index - 1];
    }
    return 0;
}
