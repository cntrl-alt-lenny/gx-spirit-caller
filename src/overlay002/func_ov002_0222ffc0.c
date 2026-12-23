struct F222ffc0_Self {
    unsigned short f0;
    struct {
        unsigned short bit0 : 1;
        unsigned short rest : 15;
    } f2;
};

struct F222ffc0_State {
    char pad[0x5a8];
    int state;
    int count;
};

extern struct F222ffc0_State data_ov002_022ce288;

/* no parameter list: the definition takes four, the original loads only r0 and r1 */
extern int func_ov002_021e104c();
extern int func_ov002_021bb950(int self, int arg2);

int func_ov002_0222ffc0(struct F222ffc0_Self *self) {
    switch (data_ov002_022ce288.state) {
    case 0x80:
        func_ov002_021e104c(self->f2.bit0, 1);
        data_ov002_022ce288.count = func_ov002_021bb950(self->f2.bit0, 0x181e);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022ce288.count == 0)
            return 0;
        func_ov002_021e104c(self->f2.bit0, 1);
        data_ov002_022ce288.count--;
        return 0x7f;
    default:
        return 0;
    }
}
