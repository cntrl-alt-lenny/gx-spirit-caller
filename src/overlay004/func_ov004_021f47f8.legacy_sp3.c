typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 value;
    u16 pad[3];
} Entry;

extern u8 data_ov004_02293bf0;
extern Entry data_ov004_0220976c[];
extern Entry data_ov004_0220976e[];
extern Entry data_ov004_02209770[];
extern Entry data_ov004_02209772[];
extern void func_ov004_021e3bf8(int a, int b, int c, int d);
extern void func_ov004_021e3ce4(int a, int b, int c, int d);

void func_ov004_021f47f8(void) {
    unsigned int i = data_ov004_02293bf0;
    if (i < 4) {
        func_ov004_021e3bf8(data_ov004_0220976c[i].value, data_ov004_02209770[i].value,
                            data_ov004_0220976e[i].value, data_ov004_02209772[i].value);
    } else {
        func_ov004_021e3ce4(0, data_ov004_0220976c[i].value, data_ov004_02209770[i].value,
                            data_ov004_0220976e[i].value);
    }
}
