/* DwcData_SendReliable: stmfd-only + arg shuffle (a, b, c) → helper(1, a, b, c).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     mov ip, r1; mov r3, r2; mov r1, r0; mov r2, ip
 *     mov r0, #1; bl DwcData_BeginReliableSend(1, a, b, c)
 *     pop
 */
extern int DwcData_BeginReliableSend(int kind, int id, void *data, int size);

int DwcData_SendReliable(int a, void *b, int c) {
    return DwcData_BeginReliableSend(1, a, b, c);
}
