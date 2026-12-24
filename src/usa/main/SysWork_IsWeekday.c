/* SysWork_IsWeekday: hard-tier forwarder — chains two void-returning calls.
 *
 *     stmdb sp!, {r3, lr}
 *     bl    SysWork_GetWeekday
 *     bl    Weekday_IsMondayToFriday
 *     ldmia sp!, {r3, pc}
 *
 * 4 ARM instructions, 0x10 bytes.
 */

extern int SysWork_GetWeekday(void);
extern int Weekday_IsMondayToFriday(int);

int SysWork_IsWeekday(void) {
    return Weekday_IsMondayToFriday(SysWork_GetWeekday());
}
