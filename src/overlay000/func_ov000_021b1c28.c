struct OverlayState {
    char pad[0xf80];
    unsigned :24;
    unsigned value:8;
};

extern struct OverlayState data_ov000_021c8c8c;

int func_ov000_021b1c28(int *value) {
    data_ov000_021c8c8c.value = *value;
    return 1;
}
