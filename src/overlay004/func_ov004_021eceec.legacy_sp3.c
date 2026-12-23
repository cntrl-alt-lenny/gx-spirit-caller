typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 attr2;
} Ov004Obj;

typedef struct {
    u8 unk_00[0x26];
    u16 unk_26;
    u8 unk_28;
    u8 unk_29;
} Ov004Entry;

typedef struct {
    Ov004Entry *entries;
    u8 unk_04[0xc];
    Ov004Obj *unk_10[5];
    Ov004Obj *unk_24[5];
    u8 unk_38[0xa];
    u16 unk_42[3];
    u16 unk_48[4];
    u8 unk_50;
    u8 unk_51;
} Ov004Work;

extern Ov004Work *data_ov004_02293bb4;

void func_ov004_021eceec(int index, int slot) {
    if (index >= data_ov004_02293bb4->unk_51) {
        return;
    }
    data_ov004_02293bb4->unk_10[slot]->attr2 =
        (data_ov004_02293bb4->unk_10[slot]->attr2 & ~0x3ff) |
        data_ov004_02293bb4->unk_42[data_ov004_02293bb4->entries[index].unk_28];
    data_ov004_02293bb4->unk_24[slot]->attr2 =
        (data_ov004_02293bb4->unk_24[slot]->attr2 & ~0x3ff) |
        data_ov004_02293bb4->unk_48[data_ov004_02293bb4->entries[index].unk_26];
}
