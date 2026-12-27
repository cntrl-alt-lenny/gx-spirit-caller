#include "game/types.h"
#include <nitro/math_crc.h>

extern u32 data_0219da78;
extern void DwcBackup_WriteBytes(u32 destination, u32 length, void *address);
extern int verify(void *expected, u32 source, u32 length, void *scratch);
extern int func_02043b70(void);
struct Block_02044384 {
    char pad[0xfe];
    short v;
};

int DWCi_BACKUPlWriteAll(void *self) {
    struct Block_02044384 *blocks = (struct Block_02044384 *)self;
    int i;
    u32 q = data_0219da78;
    void *p = self;

    for (i = 0; i < 4; i++) {
        int val = MATH_CalcCRC16((char *)self + 0x500, p, 0xfe);

        blocks[i].v = (short)val;
        do {
            DwcBackup_WriteBytes(q, 0x100, p);
        } while (verify(p, q, 0x100, (char *)self + 0x400) == 0);
        p = (char *)p + 0x100;
        q += 0x100;
    }
    return func_02043b70() != 0;
}
