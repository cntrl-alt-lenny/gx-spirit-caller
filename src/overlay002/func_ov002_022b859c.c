#include "game/ov002_animation.h"

typedef struct { int key, val, pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
typedef struct Obj02025880 Obj02025880;
extern char data_ov002_022d1910[];
extern char data_ov002_022d1410[];
extern short data_ov002_022cccc0[][3];
extern void *Script_FindObject(Obj *script, int type, int index);
extern int ScriptObject_GetValueThunk(void *object, int index);
extern int func_02025880(Obj02025880 *object);

int func_ov002_022b859c(Obj **p) {
    Ov002Selection cursor;
    int pictureIndex;
    void *obj;
    Ov002BoardEntries *board = (Ov002BoardEntries *)data_ov002_022d1410;

    cursor.raw = *(unsigned short *)(data_ov002_022d1910 + 0x90);
    if (cursor.location.area == HAND) {
        pictureIndex = (cursor.location.index - board->hands[cursor.location.player].first) % 3;
    } else {
        pictureIndex = data_ov002_022cccc0[cursor.location.area][0];
    }
    obj = Script_FindObject(*p, 3, pictureIndex + 0x2e);
    if (func_02025880(Script_FindObject(*p, 3, pictureIndex + 0x2e)) ||
            (ScriptObject_GetValueThunk(obj, 0) & 0x100)) {
        return 1;
    }
    return 0;
}
