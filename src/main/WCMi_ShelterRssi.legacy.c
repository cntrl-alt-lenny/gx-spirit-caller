extern unsigned char data_021a08bc;
extern unsigned char data_021a08c0[];

void WCMi_ShelterRssi(int sample) {
    unsigned char val;
    if (sample & 2) {
        val = (unsigned char)(sample >> 2);
    } else {
        val = (unsigned char)((sample >> 2) + 0x19);
    }
    int count = data_021a08bc;
    data_021a08c0[count % 16] = val;
    if ((unsigned int)count < 16) {
        data_021a08bc = (unsigned char)(count + 1);
    } else {
        data_021a08bc = (unsigned char)((count + 1) % 16 + 16);
    }
}
