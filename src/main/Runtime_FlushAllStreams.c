typedef struct Entry {
    int f0;
    unsigned int unused : 7;
    unsigned int state : 3;
    unsigned int rest : 22;
    char pad[0x44];
} Entry;
extern Entry gStandardInput[];
extern int Runtime_FlushStream(Entry *p);
static inline Entry *next_entry(int *i) {
    if (*i < 3) {
        return &gStandardInput[(*i)++];
    } else {
        return 0;
    }
}
int Runtime_FlushAllStreams(void) {
    Entry *p = gStandardInput;
    int result = 0;
    int i = 1;
    do {
        if (p->state != 0) {
            if (Runtime_FlushStream(p) != 0)
                result = -1;
        }
        p = next_entry(&i);
    } while (p != 0);
    return result;
}

