#include "game/ov002_areas.h"

/* Ov002_ChooseRecordedCopyInGrave ov002 shift-mask extract, asr byte, single guard */

typedef unsigned short u16;
typedef unsigned char  u8;
typedef int            s32;

struct Obj0224375c {
    u8  pad[0x14];
    s32 field14;       /* [0x14] */
};

extern int  Ov002_FindCard(int copy);
extern void Ov002_AddListTarget(void *self, int a1, int a2, int a3);

int Ov002_ChooseRecordedCopyInGrave(struct Obj0224375c *obj)
{
    int x = obj->field14;
    int r = Ov002_FindCard((unsigned)(x << 0x17) >> 0x17);   /* :9 zero-ext of field14 low bits */
    int hi = ((int)((unsigned)(r << 0x10) >> 0x10) >> 8) & 0xff;
    if (hi == 0xe) {
        Ov002_AddListTarget(obj,
                            r & 0xff,
                            GRAVE,
                            (unsigned)(obj->field14 << 0x17) >> 0x17);
    }
    return 1;
}
