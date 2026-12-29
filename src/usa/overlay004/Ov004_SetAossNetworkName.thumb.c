#pragma thumb on
#include "ov004_aoss.h"

/* Fills with the halfword at `value`. */
static inline void Fill16(const void *value, void *dst, u32 n) {
    MIi_CpuClear16(*(const u16 *)value, dst, n);
}

/* Puts the name of the network to join into the description. */
void Ov004_SetAossNetworkName(AossJoin *join, ClientNetwork *desc) {
    u16 zero = 0;

    Fill16(&zero, desc->name, sizeof(desc->name));
    desc->nameBytes = join->nameLength;
    MI_CpuCopyBytes(join->name, desc->name, desc->nameBytes);
}
