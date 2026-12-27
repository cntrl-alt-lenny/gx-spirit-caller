struct F020530e4 {
    char pad[16];
    int f10;
    char pad2[8];
    int f1c;
};
extern int DWCi_Acc_IsValidLoginId(int *login);

int DWC_CheckHasProfile(struct F020530e4 *self) {
    if (DWCi_Acc_IsValidLoginId(&self->f10) != 0) {
        if (self->f1c > 0) {
            return 1;
        }
    }
    return 0;
}
