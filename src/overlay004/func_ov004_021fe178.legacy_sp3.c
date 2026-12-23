typedef unsigned int u32;

typedef struct Entry {
    u32 attr;
    u32 value;
} Entry;

typedef struct Table {
    u32 unk0;
    u32 unk4;
    Entry *entries;
} Table;

void func_ov004_021fe178(Table *table, int index, u32 *out_hi, u32 *out_lo) {
    Entry *entries = table->entries;

    *out_hi = (entries[index].attr & 0x01ff0000) >> 16;
    *out_lo = entries[index].attr & 0xff;
}
