#include <nitro/mi.h>

struct Settings {
    unsigned int pad;
    unsigned mode:3;
};

struct OverlayState {
    unsigned char pad[0xfc0];
    unsigned :19;
    unsigned flag19:1;
};

extern struct Settings data_02104e6c;
extern struct OverlayState data_ov000_021c8b60;
extern unsigned char data_ov000_021c7bac[0x1f8c];
extern unsigned char data_ov000_021c7b70[];
extern unsigned char data_ov000_021c7b64[];

extern void func_ov000_021b3144(unsigned int mode);
extern int func_ov000_021b2134(void);
extern int func_0202ada4(int a0);
extern int func_0202c1f8(int a0);

void func_ov000_021b1114(void) {
    Fill32(0, data_ov000_021c7bac, sizeof(data_ov000_021c7bac));
    func_ov000_021b3144(data_02104e6c.mode);
    func_ov000_021b2134();
    func_0202ada4((int)data_ov000_021c7b70);
    func_0202c1f8((int)data_ov000_021c7b64);
    data_ov000_021c8b60.flag19 = 1;
}
