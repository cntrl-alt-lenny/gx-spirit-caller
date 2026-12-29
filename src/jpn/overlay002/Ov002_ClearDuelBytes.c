/* Ov002_ClearDuelBytes: clear size bytes at dst. */
#include <nitro/mi.h>
#include "../game/ov002_duel.h"

void Ov002_ClearDuelBytes(void *dst, int size) {
    MI_CpuFill8(dst, 0, size);
}
