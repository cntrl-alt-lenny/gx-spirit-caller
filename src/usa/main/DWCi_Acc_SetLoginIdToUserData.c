/* DWCi_Acc_SetLoginIdToUserData: copy header, init 0x400 crc buffer, store result + set flag.
 * r0=self, r1=src, r2=val. _LIT0 = 0xedb88320 (CRC32 reversed poly).
 */

#include <nitro/math_crc.h>

typedef struct { unsigned int a, b, c; } Tri;

typedef struct {
    char         _pad0[0x10];
    Tri          hdr;      /* +0x10 .. +0x1b */
    int          f1c;      /* +0x1c */
    unsigned int f20;      /* +0x20 (flags) */
    char         _pad1[0x18];
    int          f3c;      /* +0x3c */
} Obj;

void DWCi_Acc_SetLoginIdToUserData(Obj *self, Tri *src, int val) {
    unsigned char buf[0x400];

    self->hdr = *src;
    self->f1c = val;
    MATHi_CRC32InitTableRev(buf, 0xedb88320);
    self->f3c = MATH_CalcCRC32(buf, self, 0x3c);
    self->f20 |= 1;
}
