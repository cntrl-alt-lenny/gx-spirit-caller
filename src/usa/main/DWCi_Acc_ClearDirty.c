#include "../game/dwc_account.h"
#include <nitro/math_crc.h>

#include "../game/dwc_session.h"

void DWCi_Acc_ClearDirty(DwcUserData *obj) {
    unsigned char buf[0x400];

    obj->flags &= ~1;
    MATHi_CRC32InitTableRev(buf, 0xedb88320u);
    obj->crc = MATH_CalcCRC32(buf, obj, 0x3c);
}
