/* Wait for the divider and return the signed remainder. */
#include "game/hw_registers.h"
#include <nitro/types.h>

int FX_ModS32(int numer, int denom) {
    vu16 *p_divcnt = &REG_DIVCNT;
    vs32 *p_numer = (vs32 *)REG_ADDR_DIV_NUMER;
    vs32 *p_denom = (vs32 *)REG_ADDR_DIV_DENOM;
    vs32 *p_remain = (vs32 *)REG_ADDR_DIVREM_RESULT;
    *p_divcnt = 0;
    *p_numer = numer;
    *p_denom = denom;
    p_denom[1] = 0;
    while (*p_divcnt & DIVCNT_BUSY) {
        ;
    }
    return *p_remain;
}
