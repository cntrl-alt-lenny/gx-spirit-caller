/* GsData_GetReplyField: null-or-default. Calls GsData_FindReplyField(s, name); if it
 * returns null, returns gGsData_EmptyString instead. sp3.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    GsData_FindReplyField
 *     cmp   r0, #0x0
 *     ldreq r0, .L_02060cb8
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 *  .L_02060cb8: .word gGsData_EmptyString
 */

extern char *GsData_FindReplyField(char *s, char *name);
extern char gGsData_EmptyString[];

char *GsData_GetReplyField(char *s, char *name) {
    char *r = GsData_FindReplyField(s, name);
    if (r == 0) return gGsData_EmptyString;
    return r;
}
