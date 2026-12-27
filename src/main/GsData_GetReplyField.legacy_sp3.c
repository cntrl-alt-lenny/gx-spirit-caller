/* GsData_GetReplyField: null-or-default. Calls GsData_FindReplyField(s, name); if it
 * returns null, returns data_021013d8 instead. sp3.
 *
 *     stmdb sp!, {lr}
 *     sub   sp, sp, #0x4
 *     bl    GsData_FindReplyField
 *     cmp   r0, #0x0
 *     ldreq r0, .L_02060cb8
 *     add   sp, sp, #0x4
 *     ldmia sp!, {pc}
 *  .L_02060cb8: .word data_021013d8
 */

extern char *GsData_FindReplyField(char *s, char *name);
extern char data_021013d8[];

char *GsData_GetReplyField(char *s, char *name) {
    char *r = GsData_FindReplyField(s, name);
    if (r == 0) return data_021013d8;
    return r;
}
