#include <nitro/fx_mtx.h>

/* Two matrix elements as the hardware wants them: 8 bits of fraction in place of 12. */
#define PACK_PAIR(low, high) ((u16)(s16)((low) >> 4) | ((u16)(s16)((high) >> 4) << 16))

/* Writes the four matrix registers and the two start points of a rotated and scaled background,
 * so that it turns around (centerX, centerY) and is scrolled by (scrollX, scrollY), in pixels. */
void G2x_SetBGyAffine_(u32 regAddress, const struct Mtx22 *mtx, s32 centerX, s32 centerY,
                       s32 scrollX, s32 scrollY) {
    vu32 *reg = (vu32 *)regAddress;
    s32 dx;
    s32 dy;
    fx32 startX;
    fx32 startY;

    reg[0] = PACK_PAIR(mtx->m[0], mtx->m[1]);
    reg[1] = PACK_PAIR(mtx->m[2], mtx->m[3]);

    dx = scrollX - centerX;
    dy = scrollY - centerY;
    startX = mtx->m[0] * dx + mtx->m[1] * dy + (centerX << 12);
    startY = mtx->m[2] * dx + mtx->m[3] * dy + (centerY << 12);
    reg[2] = startX >> 4;
    reg[3] = startY >> 4;
}
