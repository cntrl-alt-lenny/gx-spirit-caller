typedef struct {
    char _pad_0[8];
    unsigned int :20;
    signed int index:12;
} entry_t;

entry_t *func_ov000_021b4e1c(entry_t **table, int i) {
    entry_t *entries = *table;
    return &entries[entries[i].index];
}
