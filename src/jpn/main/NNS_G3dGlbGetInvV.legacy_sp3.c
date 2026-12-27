typedef struct {
    unsigned char pad[0xfc];
    unsigned int flags;
} Data_021a18b8_02082198;

extern Data_021a18b8_02082198 gG3dGlobal;
extern int data_021a1824;
extern int data_021a18d8;
extern int MTX_Inverse43(int *src, int *out);

int *NNS_G3dGlbGetInvV(void) {
    if ((gG3dGlobal.flags & 8) == 0) {
        MTX_Inverse43(&data_021a1824, &data_021a18d8);
        gG3dGlobal.flags |= 8;
    }
    return &data_021a18d8;
}
