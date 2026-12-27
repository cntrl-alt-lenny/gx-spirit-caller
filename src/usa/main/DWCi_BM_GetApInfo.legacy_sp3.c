#include "game/types.h"
/* DWCi_BM_GetApInfo: sibling of DWCi_BACKUPlRead (LIT=0x300). */
extern u32 data_0219d998;
extern int DwcBackup_ReadBytes(u32 source, u32 size, void *address);

int DWCi_BM_GetApInfo(void *arg) {
    return DwcBackup_ReadBytes(data_0219d998, 0x300, arg) != 0;
}
