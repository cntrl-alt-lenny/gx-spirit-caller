extern char data_020fe6d8[];
extern char data_020fe6f4[];

typedef void (*FreeFn)(const char *label, void *p, int line);

typedef struct {
    void *label;
    void *value;
} Entry;

void func_02040c70(char *self, Entry *entries, int n) {
    FreeFn fn = *(FreeFn *)(self + 0x1014);
    int i;
    for (i = 0; i < n; i++) {
        if (entries[i].label != 0) {
            fn(data_020fe6d8, entries[i].label, 0);
            entries[i].label = 0;
        }
        if (entries[i].value != 0) {
            fn(data_020fe6f4, entries[i].value, 0);
            entries[i].value = 0;
        }
    }
}
