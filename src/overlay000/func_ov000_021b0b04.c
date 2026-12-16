typedef struct {
    char         _pad0[0x28];
    unsigned int :12;
    unsigned int f_28_12:8;
    unsigned int f_28_20:8;
    unsigned int :4;
    unsigned int f_2c_0:5;
} state_ov000_021b0b04_t;

extern state_ov000_021b0b04_t data_ov000_021c758c;
extern void func_ov000_021b074c(int, int, int);

void func_ov000_021b0b04(void) {
    func_ov000_021b074c(data_ov000_021c758c.f_28_12,
                        data_ov000_021c758c.f_28_20,
                        data_ov000_021c758c.f_2c_0);
}
