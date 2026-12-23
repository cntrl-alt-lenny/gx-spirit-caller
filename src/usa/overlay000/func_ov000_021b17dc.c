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
extern void func_ov000_021b179c(void);
extern int func_020371b8(int a0, int r1, int r2, int r3);

void func_ov000_021b17dc(unsigned int id) {
    struct OverlayWork *work = &data_ov000_021c7bac;
    if (data_ov000_021c8b60.active == id)
        return;
    func_ov000_021b179c();
    func_020371b8(id, -1, 0, 1);
    work->id = id;
}
