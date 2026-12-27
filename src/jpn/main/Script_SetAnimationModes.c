typedef struct {
    char pad[0x80];
    int f80;
    unsigned int on : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int f5 : 1;
    unsigned int val : 16;
    unsigned int rest : 10;
} Obj_0200f044;

typedef struct Obj Obj;
extern int Object3d_SetNodeAnimationMode(Obj_0200f044 *object, int mode, unsigned int val,
        int flag);
extern int Object3d_SetMatrixAnimationMode(Obj *o, unsigned int mode, unsigned int val, int flag);
extern int Object3d_SetColourAnimationMode(void *o, unsigned int mode, unsigned int val, int flag);
extern int Object3d_SetTextureFrameMode(void *o, unsigned int mode, unsigned int val, int flag);
extern int Object3d_SetVisibilityFrameMode(void *o, unsigned int mode, unsigned int val, int flag);

typedef struct {
    char pad[0xa4];
    void *p;
    char pad_a8[3];
    unsigned char flags;
} MainObj;

int Script_SetAnimationModes(MainObj *o, int mode, unsigned int flag, unsigned int val) {
    void *p = o->p;
    unsigned int masked = flag & 1;

    switch (mode) {
    case 0:
        if (o->flags & 1) {
            Object3d_SetNodeAnimationMode(p, 6, val, masked);
            Object3d_SetNodeAnimationMode(p, 1, val, masked);
        }
        if (o->flags & 2) {
            Object3d_SetColourAnimationMode(p, 6, val, masked);
            Object3d_SetColourAnimationMode(p, 1, val, masked);
        }
        if (o->flags & 4) {
            Object3d_SetMatrixAnimationMode(p, 6, val, masked);
            Object3d_SetMatrixAnimationMode(p, 1, val, masked);
        }
        if (o->flags & 8) {
            Object3d_SetTextureFrameMode(p, 6, val, masked);
            Object3d_SetTextureFrameMode(p, 1, val, masked);
        }
        if (o->flags & 16) {
            Object3d_SetVisibilityFrameMode(p, 6, val, masked);
            Object3d_SetVisibilityFrameMode(p, 1, val, masked);
        }
        break;
    case 1:
    case 2:
        if (o->flags & 1) {
            Object3d_SetNodeAnimationMode(p, 5, val, masked);
        }
        if (o->flags & 2) {
            Object3d_SetColourAnimationMode(p, 5, val, masked);
        }
        if (o->flags & 4) {
            Object3d_SetMatrixAnimationMode(p, 5, val, masked);
        }
        if (o->flags & 8) {
            Object3d_SetTextureFrameMode(p, 5, val, masked);
        }
        if (o->flags & 16) {
            Object3d_SetVisibilityFrameMode(p, 5, val, masked);
        }
        break;
    }
    return 1;
}
