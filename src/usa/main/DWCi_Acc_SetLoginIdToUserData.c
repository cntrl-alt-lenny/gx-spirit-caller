#include "../game/dwc_account.h"
#include <nitro/math_crc.h>
#include "../game/dwc_session.h"

void DWCi_Acc_SetLoginIdToUserData(DwcUserData *userData, DwcRecord *loginId, int profileId) {
    unsigned char buf[0x400];

    userData->loginId = *loginId;
    userData->profileId = profileId;
    MATHi_CRC32InitTableRev(buf, 0xedb88320);
    userData->crc = MATH_CalcCRC32(buf, userData, 0x3c);
    userData->flags |= 1;
}
