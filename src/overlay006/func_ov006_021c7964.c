typedef struct { int pad; unsigned int mode:3; unsigned int rest:29; } Global;
typedef struct { short sound, type; unsigned char flag, pad5, width, height, x, y, col, row; int padc, extra; } Entry;
typedef struct State State;
extern Global data_02104f4c;
extern Entry data_ov006_021ce650[], data_ov006_021ce8a8[];
extern char data_ov006_0224f448[];
extern unsigned int data_020fe130[];
extern void Fill32(int value, void *dest, int size);
extern int func_ov006_021b6f50(char *base, int kind, int val);
extern int func_ov006_021c7edc(void *self, int target);
extern int func_ov006_021c7d60(int *obj, int x, int y);
/* The original supplies self although this hardware helper has no parameters. */
extern int func_ov006_021c8278();
extern int func_ov006_021c82ac(int *obj);
extern int func_ov006_021c8e98(int *obj);
extern int func_ov006_021c8b74(int *obj);
extern int func_ov006_021c81c0(int this_, int flag);
extern int func_ov006_021c821c(int this_, int flag);
extern void *func_020211c8(unsigned int *a0);
extern int func_0202147c(int *p);
extern int func_02022234(unsigned int idx, unsigned int v);
extern int func_ov006_021c9030(State *base);
int func_ov006_021c7964(int *obj, int index, int target, int x, int y) {
    Entry *entry;
    char *base;
    if (data_02104f4c.mode == 0) entry = &data_ov006_021ce650[index];
    else entry = &data_ov006_021ce8a8[index];
    obj[0x1d] = index;
    base = data_ov006_0224f448;
    obj[0x1e] = entry->width;
    obj[0x1f] = entry->height;
    obj[0x20] = entry->col;
    obj[0x21] = entry->row;
    switch (obj[0x1d]) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        if (obj[0x16] != 0) obj[0x1e] += obj[0x17] != 0 ? 2 : 1;
        break;
    }
    if (target >= 0) func_ov006_021c7edc(obj, target);
    obj[0x24] = entry->type == 3 && obj[0x1e] % 2 != 0 ? -4 : 0;
    obj[0x25] = entry->type == 0 ? -21 : entry->type == 1 && obj[0x1f] % 2 != 0 ? -4 : 0;
    obj[0x28] = obj[0x20];
    obj[0x29] = obj[0x21];
    obj[0x2a] = 1;
    obj[0x45] = 0;
    obj[0x46] = 0;
    obj[0x47] = 0;
    Fill32(0, &obj[0x19], 8);
    switch (obj[0x1d]) {
    case 7:
        if (func_ov006_021b6f50(base, 0, obj[0x15]) == 0) obj[0x19] |= 7;
        if (func_ov006_021b6f50(base, 1, obj[0x15]) == 0) obj[0x19] |= 0x38;
        if (func_ov006_021b6f50(base, 2, obj[0x15]) == 0) obj[0x19] |= 0x1c0;
        if (func_ov006_021b6f50(base, 0, obj[0x15]) > 0) { obj[0x20] = 1; obj[0x21] = 0; }
        else if (func_ov006_021b6f50(base, 1, obj[0x15]) > 0) { obj[0x20] = 0; obj[0x21] = 1; }
        else if (func_ov006_021b6f50(base, 2, obj[0x15]) > 0) { obj[0x20] = 1; obj[0x21] = 2; }
        break;
    case 8:
        if (func_ov006_021b6f50(base, 0, obj[0x15]) == 0) obj[0x19] |= 3;
        if (func_ov006_021b6f50(base, 3, obj[0x15]) == 0) obj[0x19] |= 0xc;
        if (func_ov006_021b6f50(base, 0, obj[0x15]) > 0) { obj[0x20] = 1; obj[0x21] = 0; }
        else if (func_ov006_021b6f50(base, 3, obj[0x15]) > 0) { obj[0x20] = 0; obj[0x21] = 1; }
        break;
    }
    func_ov006_021c7d60(obj, x, y);
    func_ov006_021c8278(obj);
    if (entry->extra != 0 || (unsigned int)(obj[0x1d] - 21) <= 8) func_ov006_021c82ac(obj);
    func_ov006_021c8e98(obj);
    func_ov006_021c8b74(obj);
    func_ov006_021c81c0((int)obj, 1);
    if (entry->extra != 0 || (unsigned int)(obj[0x1d] - 21) <= 8) func_ov006_021c821c((int)obj, 1);
    obj[0] = (int)func_020211c8(data_020fe130);
    func_0202147c((int *)obj[0]);
    func_02022234(5, entry->sound);
    func_ov006_021c9030((State *)obj);
    return 1;
}
