#include "game/types.h"
#include <runtime/string.h>

extern int DwcBackup_ReadBytes(u32 source, u32 size, void *address);

int verify(void *expected, u32 source, u32 length, void *scratch) {
    if (DwcBackup_ReadBytes(source, length, scratch) == 0) {
        return 0;
    }
    if (memcmp(expected, scratch, length) == 0) {
        return 1;
    }
    return 0;
}
