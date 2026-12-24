#include <nitro/mi.h>

typedef struct { unsigned kind; void *value; unsigned arg; } Rec;
typedef struct { unsigned a; unsigned *list; unsigned flags; unsigned c,d; int n; Rec entries[128]; } Obj;
typedef struct Obj27144 Obj27144;
typedef struct Obj28804 Obj28804;
extern struct { int a; int index; char pad[0x2c]; Obj objects[1]; } data_02194260;
/* Assembly Fill32 consumes value, destination and byte count. */
extern int Script_CreateObjects(char *base, unsigned *list);
extern int func_02021c68(int *p);
extern int func_02023520(int *p);
extern int func_0202404c(int *p);
extern int func_02024594(void *p);
extern int func_020270f0(Obj27144 *p);
extern int func_020287b0(Obj28804 *p);
extern int func_0202a2a4(int *p);
int func_02021458(Obj *obj, unsigned *list) {
    int i;
    Rec *entry;
    unsigned *p;
    char *base = (char *)&data_02194260;
    if (obj == 0) obj = (Obj *)(base + 0x34 + *(int *)(base + 4) * 0x618);
    for (i = 0; i < obj->n; i++) {
        entry = &obj->entries[i];
        switch (entry->kind) {
        case 0: func_02021c68(entry->value); break;
        case 1: func_02023520(entry->value); break;
        case 2: func_0202404c(entry->value); break;
        case 3: func_02024594(entry->value); break;
        case 4: func_020270f0(entry->value); break;
        case 5: func_020287b0(entry->value); break;
        case 6: func_0202a2a4(entry->value); break;
        }
    }
    Fill32(0, obj, 0x618);
    obj->list = list;
    p = obj->list;
    for (; ; p++) {
        unsigned kind = *p >> 24;
        if (kind == 0) return 0;
        if (kind == 0xf1) {
            obj->n = Script_CreateObjects((char *)obj, p);
            break;
        }
    }
    obj->flags |= 8;
    return 1;
}




