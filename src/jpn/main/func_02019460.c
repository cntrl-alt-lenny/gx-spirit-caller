typedef struct {
    char *v[18];
} Table;

extern Table data_020b59f4;
extern int func_020193f8(int id);
extern char *func_0202c06c(int id);

char *func_02019460(int id, int alt) {
    Table t = data_020b59f4;
    int base;

    if (func_020193f8(id) != 0) {
        return t.v[id - 0x4c];
    }
    base = 0x578;
    if (alt != 0) {
        base += 0x64;
    }
    switch (id) {
    case 0x5e:
        id = 3;
        break;
    case 0x5f:
        id = 0x3a;
        break;
    }
    return func_0202c06c(base + id);
}
