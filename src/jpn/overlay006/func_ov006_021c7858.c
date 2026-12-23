typedef struct { int pad; unsigned int mode:3; unsigned int rest:29; } Global;
typedef struct { short sound, type; unsigned char flag, pad5, width, height, x, y, col, row; int padc, extra; } Entry;
typedef struct State State;
extern Global data_02104e6c;
extern Entry data_ov006_021ce530[], data_ov006_021ce788[];
extern char data_ov006_0224f328[];
extern unsigned int data_020fe050[];
extern void Fill32(int value, void *dest, int size);
extern int func_ov006_021b6e50(char *base, int kind, int val);
extern int func_ov006_021c7dd0(void *self, int target);
extern int func_ov006_021c7c54(int *obj, int x, int y);
/* The original supplies self although this hardware helper has no parameters. */
extern int func_ov006_021c816c();
extern int func_ov006_021c81a0(int *obj);
extern int func_ov006_021c8d8c(int *obj);
extern int func_ov006_021c8a68(int *obj);
extern int func_ov006_021c80b4(int this_, int flag);
extern int func_ov006_021c8110(int this_, int flag);
extern void *func_02021174(unsigned int *a0);
extern int func_02021428(int *p);
extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_ov006_021c8f24(State *base);
int func_ov006_021c7858(int *obj, int index, int target, int x, int y) {
    Entry *entry;
    char *base;
    if (data_02104e6c.mode == 0) entry = &data_ov006_021ce530[index];
    else entry = &data_ov006_021ce788[index];
    obj[0x1d] = index;
    base = data_ov006_0224f328;
    obj[0x1e] = entry->width;
    obj[0x1f] = entry->height;
    obj[0x20] = entry->col;
    obj[0x21] = entry->row;
    switch (obj[0x1d]) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        if (obj[0x16] != 0) obj[0x1e] += obj[0x17] != 0 ? 2 : 1;
        break;
    }
    if (target >= 0) func_ov006_021c7dd0(obj, target);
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
        if (func_ov006_021b6e50(base, 0, obj[0x15]) == 0) obj[0x19] |= 7;
        if (func_ov006_021b6e50(base, 1, obj[0x15]) == 0) obj[0x19] |= 0x38;
        if (func_ov006_021b6e50(base, 2, obj[0x15]) == 0) obj[0x19] |= 0x1c0;
        if (func_ov006_021b6e50(base, 0, obj[0x15]) > 0) { obj[0x20] = 1; obj[0x21] = 0; }
        else if (func_ov006_021b6e50(base, 1, obj[0x15]) > 0) { obj[0x20] = 0; obj[0x21] = 1; }
        else if (func_ov006_021b6e50(base, 2, obj[0x15]) > 0) { obj[0x20] = 1; obj[0x21] = 2; }
        break;
    case 8:
        if (func_ov006_021b6e50(base, 0, obj[0x15]) == 0) obj[0x19] |= 3;
        if (func_ov006_021b6e50(base, 3, obj[0x15]) == 0) obj[0x19] |= 0xc;
        if (func_ov006_021b6e50(base, 0, obj[0x15]) > 0) { obj[0x20] = 1; obj[0x21] = 0; }
        else if (func_ov006_021b6e50(base, 3, obj[0x15]) > 0) { obj[0x20] = 0; obj[0x21] = 1; }
        break;
    }
    func_ov006_021c7c54(obj, x, y);
    func_ov006_021c816c(obj);
    if (entry->extra != 0 || (unsigned int)(obj[0x1d] - 21) <= 8) func_ov006_021c81a0(obj);
    func_ov006_021c8d8c(obj);
    func_ov006_021c8a68(obj);
    func_ov006_021c80b4((int)obj, 1);
    if (entry->extra != 0 || (unsigned int)(obj[0x1d] - 21) <= 8) func_ov006_021c8110((int)obj, 1);
    obj[0] = (int)func_02021174(data_020fe050);
    func_02021428((int *)obj[0]);
    func_020221e0(5, entry->sound);
    func_ov006_021c8f24((State *)obj);
    return 1;
}
