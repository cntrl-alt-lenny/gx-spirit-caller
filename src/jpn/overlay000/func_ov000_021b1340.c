struct OverlayState {
    unsigned char pad[0xfc0];
    unsigned :19;
    unsigned flag19:1;
};

extern struct OverlayState data_ov000_021c8b60;

int func_ov000_021b1340(void) {
    return data_ov000_021c8b60.flag19;
}
