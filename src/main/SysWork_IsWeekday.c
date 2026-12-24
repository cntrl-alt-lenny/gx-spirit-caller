/* SysWork_IsWeekday: hard-tier forwarder — chains two void-returning calls.
 * Sibling of SysWork_GetPartOfDay (brief 010's two-call chain template).
 *
 * Disassembly (build/eur/asm/_dsd_gap@main_8.s):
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
