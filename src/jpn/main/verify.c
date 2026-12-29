#include "../game/pxi_callbacks.h"
#include "game/types.h"
#include <runtime/string.h>

int verify(void *expected, u32 source, u32 length, void *scratch) {
    if (DwcBackup_ReadBytes(source, length, scratch) == 0) {
        return 0;
    }
    if (memcmp(expected, scratch, length) == 0) {
        return 1;
    }
    return 0;
}
