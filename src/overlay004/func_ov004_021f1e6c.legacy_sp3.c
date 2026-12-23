typedef struct {
    unsigned char unk_00[0x43];
    unsigned char unk_43;
} Ov004Work02293bd4;

typedef struct {
    unsigned char unk_00[0xf5];
    unsigned char unk_f5;
    unsigned char unk_f6;
} Ov004Save021f8b00;

extern Ov004Work02293bd4 *data_ov004_02293bd4;

extern unsigned char *func_ov004_021f8b00(void);
extern void func_ov004_021f8aec(int value);
extern void func_ov004_021f8ad8(int value);
extern void func_ov004_021f1728(void);

void func_ov004_021f1e6c(int index) {
    Ov004Save021f8b00 *save = (Ov004Save021f8b00 *)func_ov004_021f8b00();
    int value;

    if (save->unk_f5 == index) {
        return;
    }
    if (index != 0) {
        value = data_ov004_02293bd4->unk_43 != 0;
    } else {
        data_ov004_02293bd4->unk_43 = save->unk_f6;
        value = 0;
    }
    func_ov004_021f8aec(index);
    func_ov004_021f8ad8(value);
    func_ov004_021f1728();
}
