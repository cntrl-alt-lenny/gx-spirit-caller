#include "game/types.h"
extern u32 data_0219d998;
extern int DwcBackup_ReadBytes(u32 source, u32 size, void *address);

int DWCi_BACKUPlRead(void *arg) {
    return DwcBackup_ReadBytes(data_0219d998, 0x400, arg) != 0;
}
