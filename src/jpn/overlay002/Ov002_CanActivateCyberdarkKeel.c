#include "../game/ov002_effect.h"

/* Ov002_CanActivateCyberdarkKeel: type-tag dispatch on halfword at self+2 (asymmetric
 * shift, bits 6:11). type==0x16 compares bit9 of the int field at +0x14
 * against bit0 of the tag halfword, returning 2 if they differ; type==0x6
 * returns 1; else 0. */

int Ov002_CanActivateCyberdarkKeel(Ov002Effect *self) {
    unsigned int type = ((unsigned int)(self->locationFlags << 20)) >> 26;
    if (type == 0x16) {
        unsigned int bit0 = ((unsigned int)(self->locationFlags << 31)) >> 31;
        unsigned int bit9 = ((unsigned int)(self->value << 22)) >> 31;
        return bit9 == bit0 ? 0 : 2;
    }
    return type == 6;
}
