typedef struct {
    unsigned char pad[0xfc];
    unsigned int flags;
} Data_021a18b8_02082198;

extern Data_021a18b8_02082198 gG3dGlobal;
extern int gNNS_G3dGlb_CameraMtx;
extern int gG3dGlb_InvViewMtx;
extern int MTX_Inverse43(int *src, int *out);

int *NNS_G3dGlbGetInvV(void) {
    if ((gG3dGlobal.flags & 8) == 0) {
        MTX_Inverse43(&gNNS_G3dGlb_CameraMtx, &gG3dGlb_InvViewMtx);
        gG3dGlobal.flags |= 8;
    }
    return &gG3dGlb_InvViewMtx;
}
