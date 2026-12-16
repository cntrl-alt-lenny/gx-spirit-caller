struct OverlayState {
    unsigned char pad[0xfc0];
    unsigned :19;
    unsigned flag19:1;
};

extern struct OverlayState data_ov000_021c8c40;

int func_ov000_021b142c(void) {
    return data_ov000_021c8c40.flag19;
}
