typedef struct {
    int obj;
    int idx;
} Slot_ov002_022bdb88;

typedef struct {
    void *res;
    int count;
} Def_ov002_022bdb88;

extern Def_ov002_022bdb88 data_ov002_022ccf9c[];
extern int Script_Open(void *);
extern int Script_Start(int);
extern int Script_SetCloseCallback(int, void *, void *);
extern int Script_FindObject(int, int, int);
extern void ScriptObject_SetValue(int, int, int);
extern void func_ov002_022bdc34(int *obj);

int func_ov002_022bda78(Slot_ov002_022bdb88 *slots, int idx, unsigned int pos, int *v1, int *v2) {
    Def_ov002_022bdb88 *def = &data_ov002_022ccf9c[idx];
    Slot_ov002_022bdb88 *slot;
    int i;
    int h;
    int x, y;
    int n;

    for (n = 0; n < 16; n++) {
        if (slots[n].obj == 0) {
            break;
        }
    }
    if (n == 16) {
        return 0;
    }
    slot = &slots[n];
    slot->obj = Script_Open(def->res);
    slot->idx = idx;
    Script_Start(slots[n].obj);
    Script_SetCloseCallback(slots[n].obj, func_ov002_022bdc34, slot);
    {
        unsigned short lo = pos;
        unsigned short hi = pos >> 16;
        x = (short)lo;
        y = (short)hi;
    }
    for (i = 0; i < def->count; i++) {
        h = Script_FindObject(slot->obj, 3, i);
        ScriptObject_SetValue(h, 13, x);
        ScriptObject_SetValue(h, 15, y);
        if (v1 == 0) {
            ScriptObject_SetValue(h, 3, 0);
            ScriptObject_SetValue(h, 4, 0);
            ScriptObject_SetValue(h, 5, 0);
        } else {
            ScriptObject_SetValue(h, 3, v1[0]);
            ScriptObject_SetValue(h, 4, v1[1]);
            ScriptObject_SetValue(h, 5, v1[2]);
        }
        if (v2 == 0) {
            ScriptObject_SetValue(h, 6, 0);
            ScriptObject_SetValue(h, 7, 0);
            ScriptObject_SetValue(h, 8, 0);
        } else {
            ScriptObject_SetValue(h, 6, v2[0]);
            ScriptObject_SetValue(h, 7, v2[1]);
            ScriptObject_SetValue(h, 8, v2[2]);
        }
    }
    return slot->obj;
}
