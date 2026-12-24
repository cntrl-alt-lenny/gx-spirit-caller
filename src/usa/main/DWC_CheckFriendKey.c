/* DWC_CheckFriendKey: tail-call w/ arg-shuffle + struct deref.
 * DWC_Acc_CheckFriendKey(key, p->f_24).
 */

extern int DWC_Acc_CheckFriendKey(unsigned long long key, int code);

typedef struct {
    char _pad[0x24];
    int  f_24;
} state_02053544_t;

int DWC_CheckFriendKey(state_02053544_t *p, unsigned long long key) {
    return DWC_Acc_CheckFriendKey(key, p->f_24);
}
