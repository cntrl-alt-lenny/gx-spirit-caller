#include <nitro/mi.h>

typedef struct {
    unsigned kind;
    void *value;
    unsigned arg;
} Rec;

typedef struct {
    unsigned a;
    unsigned *list;
    unsigned flags;
    unsigned c, d;
    int n;
    Rec entries[128];
} Obj;

typedef struct Obj27144 Obj27144;
typedef struct Obj28804 Obj28804;
extern struct {
    int a;
    int index;
    char pad[0x2c];
    Obj objects[1];
} data_02194340; /* Assembly Fill32 consumes value, destination and byte count. */
extern int Script_CreateObjects(char *script, unsigned *list);
extern int Script_ReleaseSharedObject(int *p);
extern int Script_ReleaseCamera(int *p);
extern int Script_ReleaseLightSet(int *value);
extern int Script_ReleaseModel(void *p);
extern int Script_ReleaseBackground(Obj27144 *p);
extern int Script_ReleaseSprite(Obj28804 *p);
extern int Script_ReleaseEffect(int *p);

int Script_ReplaceObjects(Obj *obj, unsigned *list) {
    int i;
    Rec *entry;
    unsigned *p;
    char *base = (char *)&data_02194340;

    if (obj == 0) {
        obj = (Obj *)(base + 0x34 + *(int *)(base + 4) * 0x618);
    }
    for (i = 0; i < obj->n; i++) {
        entry = &obj->entries[i];
        switch (entry->kind) {
        case 0:
            Script_ReleaseSharedObject(entry->value);
            break;
        case 1:
            Script_ReleaseCamera(entry->value);
            break;
        case 2:
            Script_ReleaseLightSet(entry->value);
            break;
        case 3:
            Script_ReleaseModel(entry->value);
            break;
        case 4:
            Script_ReleaseBackground(entry->value);
            break;
        case 5:
            Script_ReleaseSprite(entry->value);
            break;
        case 6:
            Script_ReleaseEffect(entry->value);
            break;
        }
    }
    Fill32(0, obj, 0x618);
    obj->list = list;
    p = obj->list;
    for (;; p++) {
        unsigned kind = *p >> 24;

        if (kind == 0) {
            return 0;
        }
        if (kind == 0xf1) {
            obj->n = Script_CreateObjects((char *)obj, p);
            break;
        }
    }
    obj->flags |= 8;
    return 1;
}
