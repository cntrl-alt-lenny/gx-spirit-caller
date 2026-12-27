typedef struct {
    char              _pad[0x4];
    volatile unsigned int f_4;
    volatile unsigned int f_8;
} state_v_t;

unsigned long long DWCi_Acc_GetFriendKey(state_v_t *p) {
    unsigned int hi = p->f_8;
    unsigned int lo = p->f_4;
    return ((unsigned long long)hi << 32) | lo;
}
