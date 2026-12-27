typedef struct {
    char           _pad[0x68];
    unsigned short flags;
    char           _6a[0x6];
    unsigned char  mode;
} ent_02037be4_t;

extern ent_02037be4_t *Sound_FindEntry(int id);

int Sound_GetStatus(int id) {
    ent_02037be4_t *entry = Sound_FindEntry(id);
    unsigned short flags;
    int result;

    if (entry == 0) {
        return 0;
    }
    flags = entry->flags;
    if ((flags & 0x1) && !(flags & 0x400)) {
        return entry->mode == 3 ? 0x40 : 0x20;
    }
    if (flags & 0x2000) {
        return 4;
    }
    if (flags & 0x4000) {
        return 8;
    }
    if (flags & 0x800) {
        return 1;
    }
    result = 3;
    if (flags & 0x400) {
        result |= 0x10;
    }
    return result;
}
