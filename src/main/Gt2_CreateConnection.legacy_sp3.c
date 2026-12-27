#include <runtime/string.h>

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
    int size1;
    int size2;
} Owner;
extern void *func_02064a88(void);
extern void GsMem_Free(void *block);
extern int *func_02064d10(void *p, int a, short b);
extern int Gs_GetMilliseconds(void);
extern int func_02061540(char *s, int param1);
extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(void *));
extern void DArray_FreeArray(void *p);
extern void GsHash_SetItem(Self02054568 *self, void *param1);

int Gt2_CreateConnection(Owner *owner, int **out, int key, short kind) {
    Entry *entry = 0;
    if (func_02064d10(owner, key, kind) != 0) return 5;
    entry = (Entry *)func_02064a88();
    if (entry != 0) {
        memset(entry, 0, 0xa0);
        entry->key = key;
        entry->kind = kind;
        entry->owner = owner;
        entry->time = Gs_GetMilliseconds();
        entry->time2 = entry->time;
        entry->x = 0;
        entry->y = 0;
        if (func_02061540(entry->first, owner->size2) != 0) {
            if (func_02061540(entry->second, owner->size1) != 0) {
                entry->a = DArray_CreateArray(0x10, 0x40, 0);
                if (entry->a != 0) {
                    entry->b = DArray_CreateArray(0x10, 0x40, 0);
                    if (entry->b != 0) {
                        entry->c = DArray_CreateArray(4, 2, 0);
                        if (entry->c != 0) {
                            entry->d = DArray_CreateArray(4, 2, 0);
                            if (entry->d != 0) {
                                GsHash_SetItem(owner->list, &entry);
                                *out = func_02064d10(owner, key, kind);
                                if (*out != 0) return 0;
                            }
                        }
                    }
                }
            }
        }
    }
    if (entry != 0) {
        GsMem_Free(*(void **)entry->first);
        GsMem_Free(*(void **)entry->second);
        if (entry->a != 0) DArray_FreeArray(entry->a);
        if (entry->b != 0) DArray_FreeArray(entry->b);
        if (entry->c != 0) DArray_FreeArray(entry->c);
        if (entry->d != 0) DArray_FreeArray(entry->d);
        GsMem_Free(entry);
    }
    return 1;
}
