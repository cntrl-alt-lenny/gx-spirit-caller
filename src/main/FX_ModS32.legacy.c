/* Wait for the divider and return the signed remainder. */
#include <nitro/types.h>

int FX_ModS32(int numer, int denom) {
    vu16 *p_divcnt = (vu16 *)0x04000280;
    vs32 *p_numer = (vs32 *)0x04000290;
    vs32 *p_denom = (vs32 *)0x04000298;
    vs32 *p_remain = (vs32 *)0x040002a8;
    *p_divcnt = 0;
    *p_numer = numer;
    *p_denom = denom;
    p_denom[1] = 0;
    while (*p_divcnt & 0x8000) {
        ;
    }
    return *p_remain;
}
