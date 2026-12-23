typedef struct {
    unsigned short value;
    unsigned short unused[3];
} Entry;

extern Entry data_ov004_02209490[];
extern Entry data_ov004_02209492[];
extern Entry data_ov004_02209494[];
extern Entry data_ov004_02209496[];
extern unsigned char data_ov004_02293b6c;
extern int func_0208bd88(int numer, int denom);
extern void func_ov004_021e3bf8(int a, int b, int c, int d);
extern void func_ov004_021f8be8(int a);

void func_ov004_021e9c78(int dir) {
    if (dir == 1) {
        data_ov004_02293b6c = func_0208bd88(data_ov004_02293b6c + 2, 3);
    } else {
        data_ov004_02293b6c = func_0208bd88(data_ov004_02293b6c + 1, 3);
    }
    func_ov004_021f8be8(8);
    func_ov004_021e3bf8(data_ov004_02209490[data_ov004_02293b6c].value,
                        data_ov004_02209494[data_ov004_02293b6c].value,
                        data_ov004_02209492[data_ov004_02293b6c].value,
                        data_ov004_02209496[data_ov004_02293b6c].value);
}
