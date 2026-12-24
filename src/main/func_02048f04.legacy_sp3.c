/* func_02048f04: "has enough time elapsed since the stored tick" gate,
 * sibling of Gs_GetMilliseconds.legacy_sp3.c / func_02054b9c.c (same
 * OS_GetTick + _ll_udiv(<<6, 0x82ea, 0) idiom, but this one also
 * diffs against a stored 64-bit field first and, on expiry, calls
 * func_02055fec and restores the field).
 *
 *     r4 = gDwcFriends                    ; s
 *     D  = OS_GetTick()                    ; now
 *     field = *(s+0xc)  (64-bit)
 *     diff = (now - field) << 6
 *     result = _ll_udiv(diff, 0x82ea, 0)   ; returns 64-bit here (r1 tested)
 *     if ((unsigned long long)result >= 300) {
 *         s->+0x8 += 1
 *         gDwcFriends->+0x4 -> func_02055fec()
 *         now = OS_GetTick()
 *         gDwcFriends->+0xc (64-bit) = now
 *     }
 *     return result_of_func_02055fec_or_0
 */

#include <nitro/os_time.h>

extern void *gDwcFriends;
extern long long _ll_udiv(int lo, int hi, unsigned int c, int d);
extern int func_02055fec(void **a0);

int func_02048f04(void) {
    int r5 = 0;
    void *s = gDwcFriends;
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
        r5 = func_02055fec(*(void ***)((char *)gDwcFriends + 4));
        now = OS_GetTick();
        *(long long *)((char *)gDwcFriends + 0xc) = now;
    }
    return r5;
}
