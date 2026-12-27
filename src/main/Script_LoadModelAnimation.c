#include <runtime/stdio.h>

typedef struct Cont0200afc8 Cont0200afc8;
typedef struct Src13 Src13;
typedef struct Dst13 Dst13;
typedef struct Header Header;
typedef struct Result Result;
typedef struct Obj_0200f044 Obj_0200f044;
typedef struct Obj Obj;
typedef struct LookupObj LookupObj;
typedef struct {
    char bytes[0x68];
} Archive;

typedef struct {
    char pad[0x80];
    void *w80;
    int pad84;
    Cont0200afc8 *w88;
} Sub;

typedef struct {
    void *w0;
    void *arr[3];
    Sub *w10;
    short h14;
    unsigned char b0 : 1;
    unsigned char rest : 7;
    unsigned char flags;
} P;

typedef struct {
    char pad[0x94];
    P p;
} Main;

typedef struct {
    const char *resource;
    int pad;
    const char *name80;
    int padc;
    const char *name88;
} Info;

extern void Task_Invoke(void *block);
extern void *Object3d_LoadFile(const char *path);
extern int Object3d_FreeNodeAnimation(void *block);
extern int Object3d_FreeMatrixTracks(Cont0200afc8 *group);
extern Dst13 *Object3d_CreateNodeAnimation(Src13 *file);
extern Result *Object3d_CreateMatrixTracks(Header *src);
extern int Object3d_SetNodeAnimationMode(Obj_0200f044 *object, int mode, unsigned int val,
        int flag);
extern int Object3d_SetMatrixAnimationMode(Obj *o, unsigned int mode, unsigned int val, int flag);
extern char *Script_GetCurrent(void);
extern void *Script_FindObject(LookupObj *script, int type, int index);
extern int func_0207dca8(int arg);
extern int func_0207dcf8(void *self);
extern int func_0207dd20(Archive *self, const char *name, Header *file);
extern const char data_020c68ec[];
extern const char data_020c68f0[];

int Script_LoadModelAnimation(Main *o, int idx, unsigned int flags, Info *info) {
    P *p = &o->p;
    Archive archive;
    char name[0x20];
    void *v;

    idx = (signed char)idx;
    if (idx >= 0 && p->arr[idx] != 0) {
        Task_Invoke(p->arr[idx]);
        p->arr[idx] = 0;
    }
    if (p->b0) {
        char *base = Script_FindObject((LookupObj *)Script_GetCurrent(), 3, p->h14);

        v = *(void **)(base + idx * 4 + 0x98);
        p->arr[idx] = v;
    } else if (idx < 0) {
        v = p->w0;
    } else {
        v = Object3d_LoadFile(info->resource);
        p->arr[idx] = v;
    }
    if (func_0207dd20(&archive, data_020c68ec, (Header *)v) == 0) {
        return 0;
    }
    if ((flags & 1) && (p->w10->w80 == 0 || !(flags & 0x80))) {
        if (p->w10->w80 != 0) {
            Object3d_FreeNodeAnimation(p->w10->w80);
            p->w10->w80 = 0;
            p->flags &= ~1;
        }
        if (info->name80 != 0) {
            sprintf(name, data_020c68f0, info->name80);
            p->w10->w80 = Object3d_CreateNodeAnimation((Src13 *)func_0207dca8((int)name));
            p->flags |= 1;
            Object3d_SetNodeAnimationMode((Obj_0200f044 *)p->w10, 0, 0, 1);
            Object3d_SetNodeAnimationMode((Obj_0200f044 *)p->w10, 1, 0, 1);
        }
    }
    if ((flags & 4) && (p->w10->w88 == 0 || !(flags & 0x80))) {
        if (p->w10->w88 != 0) {
            Object3d_FreeMatrixTracks(p->w10->w88);
            p->w10->w88 = 0;
            p->flags &= ~4;
        }
        if (info->name88 != 0) {
            sprintf(name, data_020c68f0, info->name88);
            p->w10->w88 = (Cont0200afc8 *)Object3d_CreateMatrixTracks((Header *)func_0207dca8((int)name));
            p->flags |= 4;
            Object3d_SetMatrixAnimationMode((Obj *)p->w10, 0, 0, 1);
            Object3d_SetMatrixAnimationMode((Obj *)p->w10, 1, 0, 1);
        }
    }
    func_0207dcf8(&archive);
    return 1;
}
