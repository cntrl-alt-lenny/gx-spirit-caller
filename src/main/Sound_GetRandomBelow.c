/* Sound_GetRandomBelow: C-42 — sign-clamp + helper + multiply + u16-shift.
 *
 *   push {r4, lr}; mov r4, r0
 *   cmp r4, #1; movle r0, #0; pople              ; if n <= 1 return 0
 *   bl Sound_GetRandomValue
 *   lsl r0, r0, #16; lsr r0, r0, #16             ; (unsigned short) cast
 *   mul r0, r4, r0
 *   lsr r0, r0, #16
 *   pop
 */

extern unsigned int Sound_GetRandomValue(void);

unsigned int Sound_GetRandomBelow(int n) {
    if (n <= 1) return 0;
    return ((unsigned int)n * (unsigned short)Sound_GetRandomValue()) >> 16;
}
