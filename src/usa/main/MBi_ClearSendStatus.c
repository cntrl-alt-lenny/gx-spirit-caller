typedef struct {
    char pad[0xd];
    unsigned char b0, b1, b2, b3, b4;
} T_020a32e4;

extern T_020a32e4 data_021a9770;

void MBi_ClearSendStatus(void) {
    data_021a9770.b0 = 0;
    data_021a9770.b1 = 0;
    data_021a9770.b2 = 0;
    data_021a9770.b3 = 0;
    data_021a9770.b4 = 0;
}
