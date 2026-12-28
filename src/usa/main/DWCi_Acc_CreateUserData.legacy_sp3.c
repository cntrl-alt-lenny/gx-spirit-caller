#include "../game/dwc_session.h"

#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

extern void DWCi_Acc_CreateTempLoginId(void *self);
extern void MATHi_CRC32InitTableRev(unsigned int *table, unsigned int poly);
extern int MATH_CalcCRC32(unsigned int *table, const void *data, int size);

void DWCi_Acc_CreateUserData(DwcUserData *self, int value) {
    unsigned int table[256];
    MI_CpuFill8(self, 0, 0x40);
    self->size = 0x40;
    self->profileId = 0;
    self->gameCode = value;
    DWCi_Acc_CreateTempLoginId(&self->tempLoginId);
    DWCi_Acc_SetFlag_DataType(&self->loginId, 0);
    MATHi_CRC32InitTableRev(table, 0xedb88320);
    self->crc = MATH_CalcCRC32(table, self, 0x3c);
    self->flags |= 1;
}
