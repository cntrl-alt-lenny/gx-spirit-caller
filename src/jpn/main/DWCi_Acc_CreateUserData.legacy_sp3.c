#include <nitro/dwc_friend.h>
#include <nitro/mi.h>

extern void DWCi_Acc_CreateTempLoginId(void *self);
extern void MATHi_CRC32InitTableRev(unsigned int *table, unsigned int poly);
extern int MATH_CalcCRC32(int table, int data, int size);

struct F020532f4 {
    unsigned int size;
    unsigned int state[3];
    unsigned int other[3];
    int count;
    unsigned int flags;
    int value;
    unsigned int reserved[5];
    int crc;
};

void DWCi_Acc_CreateUserData(struct F020532f4 *self, int value) {
    unsigned int table[256];
    MI_CpuFill8(self, 0, 0x40);
    self->size = 0x40;
    self->count = 0;
    self->value = value;
    DWCi_Acc_CreateTempLoginId(self->state);
    DWCi_Acc_SetFlag_DataType(self->other, 0);
    MATHi_CRC32InitTableRev(table, 0xedb88320);
    self->crc = MATH_CalcCRC32((int)table, (int)self, 0x3c);
    self->flags |= 1;
}
