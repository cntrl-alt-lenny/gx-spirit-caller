typedef struct {
    char         _pad[0x20];
    unsigned int f_20;
} state_20_t;

int DWCi_Acc_IsDirty(state_20_t *p) {
    return (p->f_20 & 1) == 1;
}
