/* DWCi_Acc_ClearDirty — main, cls D. r4=obj. obj->x20 &= ~1 (bic, stored back first).
   MATHi_CRC32InitTableRev(&buf, 0xedb88320) over a 0x400 stack buffer, then
   obj->x3c = MATH_CalcCRC32(&buf, obj, 0x3c). */
#include <nitro/math_crc.h>

typedef struct Obj {
    unsigned char _p00[0x20];
    int           x20;    /* +0x20 */
    unsigned char _p24[0x18];
    int           x3c;    /* +0x3c */
} Obj;

void DWCi_Acc_ClearDirty(Obj *obj)
{
    unsigned char buf[0x400];

    obj->x20 &= ~1;
    MATHi_CRC32InitTableRev(buf, 0xedb88320u);
    obj->x3c = MATH_CalcCRC32(buf, obj, 0x3c);
}
