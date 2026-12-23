/* func_02000ec8: set field, set flag, call, restore field. */

typedef struct {
    char _pad0[0x3c];
    int  f_3c;
    char _pad1[0xb24];
    int  f_b64;
} state_021040ac_t;

extern state_021040ac_t data_02103fcc;
extern void func_02000cc4(void);

void func_02000ec8(void) {
    data_02103fcc.f_b64 = 6;
    data_02103fcc.f_3c = 1;
    func_02000cc4();
    data_02103fcc.f_b64 = 3;
}
