typedef struct {
    int value;
    int id;
    int f8;
    int fc;
} Slot_0200c23c;

typedef struct {
    char pad[0x1e4];
    Slot_0200c23c slots[8];
} Table_0200c23c;

int Object3d_SetPaletteOverride(Table_0200c23c *table, int key, int value) {
    int i;

    for (i = 0; i < 8; i++) {
        if (table->slots[i].id < 0 || key == table->slots[i].id) {
            break;
        }
    }
    if (i == 8) {
        return 0;
    }
    table->slots[i].value = value;
    table->slots[i].id = key;
    return 1;
}
