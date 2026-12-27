extern int DWC_Acc_CheckFriendKey(unsigned long long id, int extra);

typedef struct {
    char _pad[0x24];
    int  f_24;
} state_02053544_t;

int DWC_CheckFriendKey(state_02053544_t *p, unsigned long long key) {
    return DWC_Acc_CheckFriendKey(key, p->f_24);
}
