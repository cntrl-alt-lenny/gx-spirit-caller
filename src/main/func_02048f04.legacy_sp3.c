/* func_02048f04: "has enough time elapsed since the stored tick" gate,
 * sibling of func_02055330.legacy_sp3.c / func_02054b9c.c (same
 * OS_GetTick + _ll_udiv(<<6, 0x82ea, 0) idiom, but this one also
 * diffs against a stored 64-bit field first and, on expiry, calls
 * func_02055fec and restores the field).
 *
 *     r4 = data_0219dc80                    ; s
 *     D  = OS_GetTick()                    ; now
 *     field = *(s+0xc)  (64-bit)
 *     diff = (now - field) << 6
 *     result = _ll_udiv(diff, 0x82ea, 0)   ; returns 64-bit here (r1 tested)
 *     if ((unsigned long long)result >= 300) {
 *         s->+0x8 += 1
 *         data_0219dc80->+0x4 -> func_02055fec()
 *         now = OS_GetTick()
 *         data_0219dc80->+0xc (64-bit) = now
 *     }
 *     return result_of_func_02055fec_or_0
 */

#include <nitro/os_time.h>

extern void *data_0219dc80;
extern long long _ll_udiv(int lo, int hi, unsigned int c, int d);
extern int func_02055fec(void **a0);

int func_02048f04(void) {
    int r5 = 0;
    void *s = data_0219dc80;
    long long now;
    long long field;
    long long diff;
    long long result;

    now = OS_GetTick();
    field = *(long long *)((char *)s + 0xc);
    diff = now - field;
    diff <<= 6;
    result = _ll_udiv((int)diff, (int)(diff >> 32), 0x82ea, 0);

    if ((unsigned long long)result >= 300) {
        *(int *)((char *)s + 0x8) += 1;
        r5 = func_02055fec(*(void ***)((char *)data_0219dc80 + 4));
        now = OS_GetTick();
        *(long long *)((char *)data_0219dc80 + 0xc) = now;
    }
    return r5;
}
