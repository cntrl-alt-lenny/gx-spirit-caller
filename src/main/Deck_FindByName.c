/* Deck_FindByName: search-and-return-index. For i in [0, 0x91),
 * call f2(p, f1(i)); if it returns zero, return i. Else return 0
 * after exhausting.
 *
 *     stmdb sp!, {r3, r4, r5, lr}
 *     mov   r5, r0                        ; save p
 *     mov   r4, #0x0                       ; i = 0
 *  .L_02011a48:
 *     mov   r0, r4
 *     bl    Deck_GetName
 *     mov   r1, r0
 *     mov   r0, r5
 *     bl    strcmp
 *     cmp   r0, #0x0
 *     moveq r0, r4
 *     ldmeqia sp!, {r3, r4, r5, pc}
 *     add   r4, r4, #0x1
 *     cmp   r4, #0x91
 *     blo   .L_02011a48
 *     mov   r0, #0x0
 *     ldmia sp!, {r3, r4, r5, pc}
 */

#include <runtime/string_compare.h>

extern char *Deck_GetName(int i);

int Deck_FindByName(void *p) {
    unsigned int i;
    for (i = 0; i < 0x91u; i++) {
        if (strcmp(p, Deck_GetName(i)) == 0) return i;
    }
    return 0;
}
