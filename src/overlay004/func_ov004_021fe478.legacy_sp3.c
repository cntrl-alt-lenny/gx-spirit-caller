typedef struct {
    int words[2];
} Entry;

typedef struct {
    char pad0[8];
    Entry *entries;
} Table;

Entry *func_ov004_021fe478(Table *table, int index) {
    return &table->entries[index];
}
