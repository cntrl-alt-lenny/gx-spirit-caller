typedef struct Entry {
    short id;
    char rest[0x16];
} Entry;
extern Entry data_020c95b4[];
extern int func_0202bc5c(int value);

Entry *func_ov007_021b2df0(void *unused, int value) {
    Entry *entry = data_020c95b4;
    value = func_0202bc5c(value);
    while (entry->id >= 0) {
        if (entry->id == value) {
            return entry;
        }
        entry++;
    }
    return 0;
}
