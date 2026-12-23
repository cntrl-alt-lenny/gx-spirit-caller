typedef struct {
    char _pad[0xc];
} entry_0203276c_t;

typedef struct {
    char              _pad[0xe74];
    entry_0203276c_t *entries;
    char              _pad2[0x2c];
    int               count;
} obj_0203276c_t;

extern int DWC_IsValidFriendData(entry_0203276c_t *e);
extern void func_02053530(entry_0203276c_t *e);

void func_02032718(obj_0203276c_t *o) {
    int i;

    for (i = 0; i < o->count; i++) {
        if (DWC_IsValidFriendData(&o->entries[i]) == 1) {
            func_02053530(&o->entries[i]);
        }
    }
}
