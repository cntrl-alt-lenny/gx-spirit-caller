/* SysWork_GetWeekdayAfter: (x + SysWork_GetDay(x)) mod 7 — magic-number divide.
 *
 *     push  {r4, lr}
 *     mov   r4, r0
 *     bl    SysWork_GetDay
 *     add   ip, r4, r0
 *     ldr   r3, .L_020190bc       ; 0x92492493 (magic for /7)
 *     lsr   r1, ip, #0x1f
 *     smull r2, r0, r3, ip
 *     add   r0, ip, r0
 *     add   r0, r1, r0, asr #0x2
 *     mov   r2, #0x7
 *     smull r0, r1, r2, r0
 *     sub   r0, ip, r0
 *     pop   {r4, pc}
 */

extern int SysWork_GetDay(void);

int SysWork_GetWeekdayAfter(int x) {
    int y = x + SysWork_GetDay();
    return y % 7;
}
