typedef struct Entry {
    int f0;
    unsigned int unused : 7;
    unsigned int state : 3;
    unsigned int rest : 22;
    char pad[0x44];
} Entry;
extern Entry data_02102638[];
extern int func_020a7008(void *p);
static inline Entry *next_entry(int *i) {
    if (*i < 3) {
        return &data_02102638[(*i)++];
    } else {
        return 0;
    }
}
int func_020a6bec(void) {
    Entry *p = data_02102638;
    int result = 0;
    int i = 1;
    do {
        if (p->state != 0) {
            if (func_020a7008(p) != 0)
                result = -1;
        }
        p = next_entry(&i);
    } while (p != 0);
    return result;
}

