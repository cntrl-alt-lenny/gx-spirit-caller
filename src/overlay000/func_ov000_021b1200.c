struct Settings {
    unsigned int pad;
    unsigned mode:3;
};

struct OverlayState {
    unsigned char pad[0xfc0];
    unsigned :19;
    unsigned flag19:1;
};

extern struct Settings data_02104f4c;
extern struct OverlayState data_ov000_021c8c40;
extern unsigned char data_ov000_021c7c8c[0x1f8c];
extern unsigned char data_ov000_021c7c50[];
extern unsigned char data_ov000_021c7c44[];

extern void Fill32(unsigned int value, void *dest, unsigned int size);
extern void func_ov000_021b3230(unsigned int mode);
extern int func_ov000_021b2220(void);
extern int func_0202adf8(int a0);
extern int func_0202c24c(int a0);

void func_ov000_021b1200(void) {
    Fill32(0, data_ov000_021c7c8c, sizeof(data_ov000_021c7c8c));
    func_ov000_021b3230(data_02104f4c.mode);
    func_ov000_021b2220();
    func_0202adf8((int)data_ov000_021c7c50);
    func_0202c24c((int)data_ov000_021c7c44);
    data_ov000_021c8c40.flag19 = 1;
}
