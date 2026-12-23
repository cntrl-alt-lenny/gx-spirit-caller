typedef struct {
    unsigned char data[0x1e];
} Entry;

typedef struct {
    char unk_0[0xaa0];
    Entry *entries[1];
} Ov004Work;

extern Ov004Work *data_ov004_02293c6c;

extern int func_ov004_021fabf0(unsigned char *key);
extern Entry *func_ov004_021facb0(int index);

int func_ov004_021fcfa4(int a) {
    int index = func_ov004_021fabf0((unsigned char *)(a + 0xa));

    if (index == 0) {
        return 0;
    }
    data_ov004_02293c6c->entries[index - 1] = func_ov004_021facb0(index);
    return 1;
}
