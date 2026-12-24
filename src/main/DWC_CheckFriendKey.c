/* DWC_CheckFriendKey: tail-call w/ arg-shuffle + struct deref.
 * DWC_Acc_CheckFriendKey(key, p->f_24).
 *
 *     ldr ip, .L_0205355c
 *     mov r3, r0
 *     mov r0, r1
 *     mov r1, r2
 *     ldr r2, [r3, #0x24]
 *     bx  ip
 *  .L_0205355c: .word DWC_Acc_CheckFriendKey
 */

extern int DWC_Acc_CheckFriendKey(unsigned long long key, int code);

typedef struct {
    char _pad[0x24];
    int  f_24;
} state_02053544_t;

int DWC_CheckFriendKey(state_02053544_t *p, unsigned long long key) {
    return DWC_Acc_CheckFriendKey(key, p->f_24);
}
