typedef struct {
    char pad[0xd];
    unsigned char b0, b1, b2, b3, b4;
} T_020a32e4;

extern T_020a32e4 gMbGameInfoSendStatus;

void MBi_ClearSendStatus(void) {
    gMbGameInfoSendStatus.b0 = 0;
    gMbGameInfoSendStatus.b1 = 0;
    gMbGameInfoSendStatus.b2 = 0;
    gMbGameInfoSendStatus.b3 = 0;
    gMbGameInfoSendStatus.b4 = 0;
}
