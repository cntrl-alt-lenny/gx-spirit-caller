typedef struct {
    char pad0[0x80];
    void *w80;
    char pad84[4];
    void *w88;
} Sub;

typedef struct {
    void *w0;
    void *arr[3];
    Sub *w10;
    short h14;
    unsigned char b0 : 1;
} P;

typedef struct {
    char pad0[0x94];
    P p;
} Obj;

extern char *Script_GetCurrent(void);
extern void *Script_FindObject(char *script, int type, int index);
extern int Object3d_FreeNodeAnimation(void *block);
extern int Object3d_FreeMatrixTracks(void *group);
extern void Task_Invoke(void *block);

int Script_UnloadModelAnimation(Obj *object, int index, unsigned int flags) {
    P *p = &object->p;
    index = (signed char)index;
    void *v;

    if (p->b0) {
        char *base = Script_FindObject(Script_GetCurrent(), 3, p->h14);
        v = *(void **)(base + index * 4 + 0x98);
    } else if (index >= 0) {
        v = p->arr[index];
    } else {
        v = p->w0;
    }
    if (v == 0) {
        return 1;
    }
    if ((flags & 1) && p->w10->w80 != 0) {
        Object3d_FreeNodeAnimation(p->w10->w80);
        p->w10->w80 = 0;
    }
    if ((flags & 4) && p->w10->w88 != 0) {
        Object3d_FreeMatrixTracks(p->w10->w88);
        p->w10->w88 = 0;
    }
    if (!p->b0 && index >= 0 && p->arr[index] != 0) {
        Task_Invoke(p->arr[index]);
        p->arr[index] = 0;
    }
    return 1;
}
