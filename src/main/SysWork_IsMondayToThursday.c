/* SysWork_IsMondayToThursday: C-42 — helper1 cond + helper2 cmp-bool tail.
 *
 *   push {r3, lr}
 *   bl SysWork_IsWeekday
 *   cmp r0, #0; beq L_end
 *   bl SysWork_GetWeekday
 *   cmp r0, #5; movne r0, #1; popne
 *   L_end: mov r0, #0; pop
 */

extern int SysWork_IsWeekday(void);
extern int SysWork_GetWeekday(void);

int SysWork_IsMondayToThursday(void) {
    if (SysWork_IsWeekday() != 0) {
        if (SysWork_GetWeekday() != 5) return 1;
    }
    return 0;
}
