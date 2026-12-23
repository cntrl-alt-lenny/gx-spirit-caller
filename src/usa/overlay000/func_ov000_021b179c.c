struct OverlayState {
    unsigned char pad[0xfbc];
    unsigned int active;
};

struct OverlayWork {
    unsigned char pad[0x1f70];
    unsigned int id;
};

extern struct OverlayState data_ov000_021c8b60;
extern struct OverlayWork data_ov000_021c7bac;
extern int func_02036540(unsigned int id, int arg);

void func_ov000_021b179c(void) {
    struct OverlayWork *work = &data_ov000_021c7bac;
    if (!data_ov000_021c8b60.active)
        return;
    func_02036540(work->id, 0);
    work->id = 0;
}
