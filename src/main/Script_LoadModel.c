#include <nitro/mi.h>
#include <runtime/stdio.h>

typedef struct {
    int w[26];
} Saved;

typedef struct {
    int x, y, z;
} Vec;

typedef struct {
    const char *file;
    char *model, *a, *b, *c, *d, *e;
    Vec pos;
    int extra;
} Input;

typedef struct {
    short id;
    unsigned char pad;
    unsigned char on : 1, rest : 7;
    int w[3];
} Slot;

typedef struct {
    Saved saved;
    Input input;
    char pad94[12];
    int a0;
    char *a4;
    short a8;
    unsigned char loaded : 1, unused : 7;
    unsigned char flags;
    Vec pos, rot, scale;
    int alpha, d4, d8;
    char paddc[36];
    Slot slots[6];
    short h160, h162;
    int w164;
    short h168;
    unsigned short b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, mid : 6, top : 4;
} Obj;

typedef struct {
    unsigned int magic;
    unsigned short ver, n;
    unsigned int size;
    unsigned short offset, count;
} Header;

typedef struct {
    unsigned int magic;
    int size;
} Block;

typedef struct {
    char pad[0x5c];
    Header *file;
    Block *fat;
    char *image;
} Archive;

typedef struct {
    int key, val, pad;
} Ent;

typedef struct {
    char pad[0x14];
    int n;
    Ent ents[1];
} Lookup;

typedef struct {
    void *f00, *f04, *f08, *f0c, *f10, *f14, *f18, *f1c;
    int f20, f24, f28, f2c, f30;
} Result;

typedef struct {
    char pad[0x20];
    int f20, f24, f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50, f54, f58, f5c;
} Source;

typedef struct {
    char pad[0x18];
    int count, offset;
} Header2;

typedef struct {
    int value;
    unsigned short a, b;
    void *items;
} Entry2;

typedef struct {
    int count;
    Entry2 **entries;
} Result2;

typedef struct {
    int count;
    void *entries;
} List;

typedef struct {
    char pad[0x18];
    int f18, p1, f20, p2, f28, p3, f30, f34, f38;
} Src13;

typedef struct {
    int f0;
    char *f4, *f8, *fc;
    int f10;
    char *f14;
} Dst13;

typedef struct Obj_0200f044 Obj_0200f044;
typedef struct Obj13 Obj13;
typedef struct Obj2ac Obj2ac;
extern void Task_InvokeLocked(void *block);
extern void *Object3d_LoadFile(const char *path);
extern int Object3d_CheckFileFits(const char *path);
extern Result *Object3d_CreateModel(Source *file);
extern Dst13 *Object3d_CreateNodeAnimation(Src13 *file);
extern Result2 *Object3d_CreateMatrixTracks(Header2 *src);
extern List *Object3d_CreateColourTracks(Header2 *base);
extern List *Object3d_CreateTextureTracks(Header2 *base);
extern List *Object3d_CreateVisibilityTracks(Header2 *base);
extern void *Object3d_AllocColourStates(int count), *Object3d_AllocMatrixStates(int count),
        *Object3d_AllocTextureStates(int count), *Object3d_AllocVisibilityStates(int count);
extern void *Object3d_Create(void *model), *Object3d_CreateWithAnimation(void *, void *src,
        int flag), *Object3d_CreateChild(void *model,
    void *parent);
extern void *Object3d_CreateAnimatedChild(void *model, void *parent, void *, int mode);
extern int Object3d_SetNodeAnimationMode(Obj_0200f044 *object, int mode, unsigned int val,
        int flag);
extern int Object3d_SetMatrixAnimationMode(Obj13 *, unsigned int mode, unsigned int val, int flag);
extern int Object3d_SetColourAnimationMode(Obj2ac *, unsigned int mode, int val, int flag);

typedef struct Obj4b4 Obj4b4;
typedef struct Obj684 Obj684;
extern int Object3d_SetTextureFrameMode(Obj4b4 *, unsigned int mode, int val, int flag);
extern int Object3d_SetVisibilityFrameMode(Obj684 *, unsigned int mode, int val, int flag);
extern char *Script_GetCurrent(void);
extern void *Script_FindObject(Lookup *script, int type, int index);
extern int Script_SetSharedValue(unsigned int index, unsigned int value);
extern void *Script_GetModelObject(void *);
extern int func_0207dca8(int), func_0207dcf8(void *self), func_0207dd20(Archive *self,
        const char *name,
    Header *file);
extern char data_020c68ec[], data_020c68f0[];
extern int data_02186af0, data_02186af8;

int Script_LoadModel(Obj *o, Input *in, int id, int parent) {
    Saved saved;
    Archive archive;
    char path[32];
    int old1, old2, i;
    Result *model;
    List *anim;

    saved = o->saved;
    old1 = *(int *)((char *)o + 0x154);
    old2 = *(int *)((char *)o + 0x158);
    Fill32(0, o, 0x16c);
    o->saved = saved;
    *(int *)((char *)o + 0x154) = old1;
    *(int *)((char *)o + 0x158) = old2;
    o->input = *in;
    o->pos = in->pos;
    o->rot.x = 0;
    o->rot.y = 0;
    o->rot.z = 0;
    o->scale.x = 0x1000;
    o->scale.y = 0x1000;
    o->scale.z = 0x1000;
    o->alpha = 0x1f0;
    o->d4 = 0;
    o->d8 = 0;
    o->h162 = 0;
    o->b2 = 0;
    o->b1 = 1;
    o->b0 = 1;
    o->b5 = 1;
    o->top = 15;
    for (i = 0; i < 6; i++) {
        o->slots[i].id = -1;
        o->slots[i].on = 0;
    }
    if (id >= 0) {
        *(Header **)((char *)o + 0x94) =
            *(Header **)((char *)Script_FindObject((Lookup *)Script_GetCurrent(), 3, id) + 0x94);
        o->a8 = id;
        o->loaded = 1;
    } else if (Object3d_CheckFileFits(in->file)) {
        *(Header **)((char *)o + 0x94) = Object3d_LoadFile(in->file);
        o->loaded = 0;
        Script_SetSharedValue(28, 0);
    } else {
        o->b0 = 0;
        Script_SetSharedValue(28, 1);
        return 0;
    }
    if (func_0207dd20(&archive, data_020c68ec, *(Header **)((char *)o + 0x94)) == 0) {
        return 0;
    }
    data_02186af0 = *(int *)((char *)o + 0x154);
    data_02186af8 = *(int *)((char *)o + 0x158);
    {
        sprintf(path, data_020c68f0, in->model);
        o->a0 = func_0207dca8((unsigned long)path);
        model = Object3d_CreateModel((Source *)o->a0);
    }
    if (in->d) {
        sprintf(path, data_020c68f0, in->d);
        anim = Object3d_CreateTextureTracks((Header2 *)func_0207dca8((int)path));
        o->flags |= 8;
        if (parent >= 0) {
            o->a4 = Object3d_CreateAnimatedChild(model,
                Script_GetModelObject(Script_FindObject((Lookup *)Script_GetCurrent(), 3, parent)),
                anim, 1);
        } else {
            o->a4 = Object3d_CreateWithAnimation(model, anim, 1);
        }
        *(void **)(o->a4 + 0xa0) = Object3d_AllocTextureStates(anim->count);
        Object3d_SetTextureFrameMode((Obj4b4 *)o->a4, 0, 0, 1);
        Object3d_SetTextureFrameMode((Obj4b4 *)o->a4, 1, 0, 1);
    } else if (parent >= 0) {
        o->a4 = Object3d_CreateChild(model,
            Script_GetModelObject(Script_FindObject((Lookup *)Script_GetCurrent(), 3, parent)));
    } else {
        o->a4 = Object3d_Create(model);
    }
    Task_InvokeLocked(model);
    if (in->a) {
        sprintf(path, data_020c68f0, in->a);
        *(Dst13 **)(o->a4 + 0x80) = Object3d_CreateNodeAnimation((Src13 *)func_0207dca8((int)path));
        o->flags |= 1;
        Object3d_SetNodeAnimationMode((Obj_0200f044 *)o->a4, 0, 0, 1);
        Object3d_SetNodeAnimationMode((Obj_0200f044 *)o->a4, 1, 0, 1);
    }
    if (in->b) {
        List *p;

        sprintf(path, data_020c68f0, in->b);
        p = Object3d_CreateColourTracks((Header2 *)func_0207dca8((int)path));
        *(List **)(o->a4 + 0x90) = p;
        *(void **)(o->a4 + 0x94) = Object3d_AllocColourStates(p->count);
        o->flags |= 2;
        Object3d_SetColourAnimationMode((Obj2ac *)o->a4, 0, 0, 1);
        Object3d_SetColourAnimationMode((Obj2ac *)o->a4, 1, 0, 1);
    }
    if (in->c) {
        Result2 *p;

        sprintf(path, data_020c68f0, in->c);
        p = Object3d_CreateMatrixTracks((Header2 *)func_0207dca8((int)path));
        *(Result2 **)(o->a4 + 0x88) = p;
        *(void **)(o->a4 + 0x8c) = Object3d_AllocMatrixStates(p->count);
        o->flags |= 4;
        Object3d_SetMatrixAnimationMode((Obj13 *)o->a4, 0, 0, 1);
        Object3d_SetMatrixAnimationMode((Obj13 *)o->a4, 1, 0, 1);
    }
    if (in->e) {
        List *p;

        sprintf(path, data_020c68f0, in->e);
        p = Object3d_CreateVisibilityTracks((Header2 *)func_0207dca8((int)path));
        *(List **)(o->a4 + 0xa4) = p;
        *(void **)(o->a4 + 0xa8) = Object3d_AllocVisibilityStates(p->count);
        o->flags |= 16;
        Object3d_SetVisibilityFrameMode((Obj684 *)o->a4, 0, 0, 1);
        Object3d_SetVisibilityFrameMode((Obj684 *)o->a4, 1, 0, 1);
    }
    func_0207dcf8(&archive);
    return 1;
}
