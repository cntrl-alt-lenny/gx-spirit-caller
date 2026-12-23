typedef unsigned short u16;
typedef unsigned char u8;

struct Entry {
    u16 unk0;
    u16 unk2;
    u16 attr;
    u16 unk6;
};

struct Obj {
    char unk0[8];
    struct Entry *entries;
    u8 count;
};

static inline void SetPriority(struct Entry *entry, int value) {
    entry->attr = (entry->attr & ~0xc00) | (value << 10);
}

void func_ov004_021fe1b0(struct Obj *obj, int index, int value) {
    struct Entry *entries = obj->entries;
    int i;

    if (index >= 0) {
        entries[index].attr = (entries[index].attr & ~0xc00) | (value << 10);
        return;
    }
    for (i = 0; i < obj->count; i++) {
        SetPriority(&entries[i], value);
    }
}
