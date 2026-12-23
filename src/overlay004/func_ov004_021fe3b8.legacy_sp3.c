typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 attr01;
    u32 attr23;
} ObjAttr;

typedef struct ObjBlock {
    struct ObjBlock *prev;
    struct ObjBlock *next;
    ObjAttr *objs;
    u8 count;
} ObjBlock;

static inline void SetEffect(ObjAttr *obj, int effect, int param) {
    if (effect != 0x100 && effect != 0x300) {
        obj->attr01 = (obj->attr01 & 0xc1fffcff) | effect;
    } else {
        obj->attr01 = (obj->attr01 & 0xc1fffcff) | effect | (param << 25);
    }
}

void func_ov004_021fe3b8(ObjBlock *block, int index, int effect, int param) {
    ObjAttr *objs = block->objs;

    if (index >= 0) {
        SetEffect(&objs[index], effect, param);
    } else {
        for (index = 0; index < block->count; index++) {
            SetEffect(&objs[index], effect, param);
        }
    }
}
