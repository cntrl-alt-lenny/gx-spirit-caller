/* nitro/fx_div.h: division by the hardware.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_FX_DIV_H_
#define NITRO_FX_DIV_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Start one, then fetch its result. */
void FX_DivAsync(int numerator, int denominator);
int FX_GetDivResult(void);

#ifdef __cplusplus
}
#endif

#endif
