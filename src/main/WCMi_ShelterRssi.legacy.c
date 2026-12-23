extern unsigned char data_021a08bc;
extern unsigned char data_021a08c0[];

void WCMi_ShelterRssi(int a0) {
    unsigned char val;
    if (a0 & 2) {
        val = (unsigned char)(a0 >> 2);
    } else {
        val = (unsigned char)((a0 >> 2) + 0x19);
    }
    int count = data_021a08bc;
    data_021a08c0[count % 16] = val;
    if ((unsigned int)count < 16) {
        data_021a08bc = (unsigned char)(count + 1);
    } else {
        data_021a08bc = (unsigned char)((count + 1) % 16 + 16);
    }
}
