extern unsigned char data_ov000_021c9c18[][0xa0];
extern void func_ov000_021acae0(void *p, unsigned val);

int func_ov000_021b2324(unsigned *p) {
    func_ov000_021acae0(data_ov000_021c9c18[p[0]], p[1]);
    return 1;
}
