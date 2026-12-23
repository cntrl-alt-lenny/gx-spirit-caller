struct OverlayState {
    char pad[0xf80];
    unsigned :24;
    unsigned value:8;
};

extern struct OverlayState data_ov000_021c8bac;

int func_ov000_021b1b3c(int *value) {
    data_ov000_021c8bac.value = *value;
    return 1;
}
