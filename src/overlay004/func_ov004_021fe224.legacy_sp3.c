/* func_ov004_021fe224: move one sprite of a block to (x, y), or, when index is
 * negative, move the first sprite there and shift the others by the same
 * amount so the block keeps its shape. */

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

static inline void GetPosition(const ObjAttr *obj, u32 *x, u32 *y) {
    *x = (obj->attr01 & 0x01ff0000) >> 16;
    *y = obj->attr01 & 0xff;
}

static inline void SetPosition(ObjAttr *obj, int x, int y) {
    obj->attr01 = (obj->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021fe224(ObjBlock *block, int index, int x, int y) {
    ObjAttr *objs = block->objs;

    if (index >= 0) {
        SetPosition(&objs[index], x, y);
    } else {
        int baseX;
        int baseY;
        int i;
        int dx;
        int dy;

        GetPosition(&objs[0], (u32 *)&baseX, (u32 *)&baseY);
        SetPosition(&objs[0], x, y);
        dx = x - baseX;
        dy = y - baseY;
        for (i = 1; i < block->count; i++) {
            int objX;
            int objY;

            GetPosition(&objs[i], (u32 *)&objX, (u32 *)&objY);
            SetPosition(&objs[i], objX + dx, objY + dy);
        }
    }
}
