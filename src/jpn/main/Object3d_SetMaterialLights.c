typedef struct {
    char pad[0x40];
    char b40;
    char b41;
    char b42;
    char b43;
    char pad2[0x14];
} Entry_0200c79c;

typedef struct {
    Entry_0200c79c *entries;
    char pad[0x78];
    unsigned int rest : 31;
    unsigned int active : 1;
} Obj_0200c79c;

int Object3d_SetMaterialLights(Obj_0200c79c *object, int index, unsigned int flags) {
    Entry_0200c79c *entry;

    if (index < 0) {
        object->active = 0;
    } else {
        entry = object->entries + index;
        if (entry == 0) {
            return 0;
        }
        entry->b40 = (flags & 1) != 0;
        entry->b41 = (flags & 2) != 0;
        entry->b42 = (flags & 4) != 0;
        entry->b43 = (flags & 8) != 0;
        object->active = 1;
    }
    return 1;
}
