typedef struct Self02054568 Self02054568;
typedef struct {
    int key;
    short kind;
    short pad6;
    void *owner;
    char padc[0x10];
    int time;
    char pad20[0x24];
    char first[0xc];
    char second[0xc];
    void *a;
    void *b;
    short x;
    short y;
    char pad68[0x20];
    int time2;
    char pad8c[0xc];
    void *c;
    void *d;
} Entry;
typedef struct {
    char pad0[0xc];
    Self02054568 *list;
    char pad10[0x28];
    void *size1;
    void *size2;
} Owner;
/* The original supplies only r0 to these allocation/free thunks. */
extern int func_02064a14();
extern int func_02045364();
extern int *func_02064c9c(void *p, int a, short b);
extern void *func_020a72e0(void *dst, int value, int size);
extern int func_020552bc(void);
extern int func_020614cc(char *s, void *param1);
extern void *func_02054144(int elemSize, int count, int extra);
extern void func_020540d4(void *p);
extern void func_020544f4(Self02054568 *self, int param1);

int func_020647f0(Owner *owner, int **out, int key, short kind) {
    Entry *entry = 0;
    if (func_02064c9c(owner, key, kind) != 0) return 5;
    entry = (Entry *)func_02064a14();
    if (entry != 0) {
        func_020a72e0(entry, 0, 0xa0);
        entry->key = key;
        entry->kind = kind;
        entry->owner = owner;
        entry->time = func_020552bc();
        entry->time2 = entry->time;
        entry->x = 0;
        entry->y = 0;
        if (func_020614cc(entry->first, owner->size2) != 0) {
            if (func_020614cc(entry->second, owner->size1) != 0) {
                entry->a = func_02054144(0x10, 0x40, 0);
                if (entry->a != 0) {
                    entry->b = func_02054144(0x10, 0x40, 0);
                    if (entry->b != 0) {
                        entry->c = func_02054144(4, 2, 0);
                        if (entry->c != 0) {
                            entry->d = func_02054144(4, 2, 0);
                            if (entry->d != 0) {
                                func_020544f4(owner->list, (int)&entry);
                                *out = func_02064c9c(owner, key, kind);
                                if (*out != 0) return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    if (entry != 0) {
        func_02045364(*(void **)entry->first);
        func_02045364(*(void **)entry->second);
        if (entry->a != 0) func_020540d4(entry->a);
        if (entry->b != 0) func_020540d4(entry->b);
        if (entry->c != 0) func_020540d4(entry->c);
        if (entry->d != 0) func_020540d4(entry->d);
        func_02045364(entry);
    }
    return 1;
}
