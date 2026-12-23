typedef struct {
    unsigned long long a;
    unsigned long long b;
    unsigned short info;
    char tail[2];
} Record;

extern unsigned char data_ov004_02293b6c;
extern unsigned char data_ov004_02293b70;
extern void func_02044610(Record *rec);
extern void func_ov004_021e367c(int a);
extern int func_ov004_021e36b0(void);
extern void func_ov004_021e7958(void (*fn)(void));
extern void func_ov004_021e9c44(void);
extern void func_ov004_021e9ec8(void);
extern void func_ov004_021f8be8(int a);

void func_ov004_021e9ef0(void) {
    Record rec;

    switch (func_ov004_021e36b0()) {
    case 0:
        func_ov004_021f8be8(7);
        break;
    case 1:
        func_02044610(&rec);
        if (data_ov004_02293b6c != 0 && rec.a == 0) {
            func_ov004_021f8be8(9);
            func_ov004_021e367c(-1);
            return;
        }
        func_ov004_021f8be8(6);
        func_ov004_021e9c44();
        data_ov004_02293b70 = 1;
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021e9ec8);
}
