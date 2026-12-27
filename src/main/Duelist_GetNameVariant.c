typedef struct {
    char *v[18];
} Table;

extern Table data_020b5ae8;
extern int Duelist_IsSpirit(int id);
extern char *GameText_Get(int id);

char *Duelist_GetNameVariant(int duelist, int shortName) {
    Table names = data_020b5ae8;
    int base;

    if (Duelist_IsSpirit(duelist) != 0) {
        return names.v[duelist - 0x4c];
    }
    base = 0x578;
    if (shortName != 0) {
        base += 0x64;
    }
    switch (duelist) {
    case 0x5e:
        duelist = 3;
        break;
    case 0x5f:
        duelist = 0x3a;
        break;
    }
    return GameText_Get(base + duelist);
}
