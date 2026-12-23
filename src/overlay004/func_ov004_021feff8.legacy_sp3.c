typedef struct {
    unsigned char pad0[0x38];
} Entry;

typedef struct {
    unsigned char pad0[0x718];
    Entry entries[1];
} Work;

extern Work *data_ov004_02293c84;
extern void func_ov004_021ff024(Entry *e);

void func_ov004_021feff8(int which) {
    func_ov004_021ff024(&data_ov004_02293c84->entries[which]);
}
