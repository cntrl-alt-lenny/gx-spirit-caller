/* func_02062f4c: build a local event {f0=a0->field_58, f4=a2, f8=a1,
 * fc=Gs_GetMilliseconds(a0->field_58)}, post it to a0->field_60's queue via
 * DArray_AppendItem, and confirm the queue's count grew by exactly 1. */

extern int Gs_GetMilliseconds(void);
extern int DArray_GetCount(void *array);
extern void DArray_AppendItem(void *self, void *val);

typedef struct {
    int f0;
    int f4;
    short f8;
    int fc;
} Event_02062fc0_t;

typedef struct {
    unsigned char _pad_00[0x58];
    int field_58;
    unsigned char _pad_5c[0x4];
    void *field_60;
} Obj_02062fc0_t;

int func_02062f4c(Obj_02062fc0_t *a0, short a1, int a2) {
    Event_02062fc0_t evt = {0};
    int f58 = a0->field_58;
    int before;
    int after;

    evt.f0 = f58;
    evt.f4 = a2;
    evt.f8 = a1;
    evt.fc = Gs_GetMilliseconds();

    before = DArray_GetCount(a0->field_60);
    DArray_AppendItem(a0->field_60, &evt);
    after = DArray_GetCount(a0->field_60);
    return (before + 1) == after;
}
