#include "game/types.h"
extern u32 gDwcBackupWifiAddress;
extern void DwcBackup_WriteBytes(u32 destination, u32 length, void *address);
extern int verify(void *expected, u32 source, u32 length, void *scratch);
extern int DwcBackup_FinishWrite(void);

int DWCi_BACKUPlWritePage(char *dst, int *flags, void *arg) {
    int i;
    u32 src = gDwcBackupWifiAddress;

    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            do {
                DwcBackup_WriteBytes(src, 0x100, dst);
            } while (verify(dst, src, 0x100, arg) == 0);
        }
        dst += 0x100;
        src += 0x100;
    }
    return DwcBackup_FinishWrite() != 0;
}
