extern unsigned char data_ov000_021c9b38[][0xa0];
extern void func_ov000_021aca00(void *p, unsigned val);

int func_ov000_021b2238(unsigned *p) {
    func_ov000_021aca00(data_ov000_021c9b38[p[0]], p[1]);
    return 1;
}
