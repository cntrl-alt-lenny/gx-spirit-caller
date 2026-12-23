struct Entry {
    unsigned short value;
    unsigned short pad[3];
};

extern unsigned char data_ov004_02293bac;
extern struct Entry data_ov004_02209518[];
extern struct Entry data_ov004_0220951a[];
extern struct Entry data_ov004_0220951c[];
extern void func_ov004_021e3ce4(int a, int b, int c, int d);

void func_ov004_021ecbe4(void) {
    unsigned int i =data_ov004_02293bac;
    func_ov004_021e3ce4(i < 4 ? 2 : 3, data_ov004_02209518[i].value,
                        data_ov004_0220951c[i].value, data_ov004_0220951a[i].value);
}
