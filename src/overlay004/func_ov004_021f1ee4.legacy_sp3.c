typedef unsigned char u8;

typedef struct {
    u8 unused00[0x14];
    void *background;
    u8 unused18[0x28];
    u8 selected;
} NetworkList;

extern const u8 data_ov004_02209620[];
extern NetworkList *data_ov004_02293bd4;
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021f01cc(void);
extern int func_ov004_021f0218(void);
extern void func_ov004_021f03d4(void);
extern int func_ov004_021f0b90(int);
extern void func_ov004_021f0e64(void);
extern void func_ov004_021f1280(int, int, int);
extern int func_ov004_021f13a4(int);
extern void func_ov004_021f1b58(void);
extern void func_ov004_021f1e34(int);
extern void func_ov004_021f1e6c(int);
extern void func_ov004_021f78b0(void);
extern void func_ov004_021f8be8(int);
extern void func_ov004_021fa898(int, int, int, int, int);

void func_ov004_021f1ee4(int selection) {
    int row;

    if (!func_ov004_021f13a4(selection)) {
        func_ov004_021f8be8(9);
        return;
    }

    switch (selection) {
    case 2:
    case 3:
        func_ov004_021f8be8(6);
        func_ov004_021f1e6c(((selection - 2) ^ 1) != 0);
        return;
    case 7:
    case 8:
        func_ov004_021f8be8(6);
        func_ov004_021f1e34(((selection - 7) ^ 1) != 0);
        return;
    }

    data_ov004_02293bd4->selected = selection;
    if (selection == 11 || selection == 12) {
        func_ov004_021f03d4();
        if (!func_ov004_021f0218()) {
            func_ov004_021f8be8(9);
            func_ov004_021fa898(6, 1, 1, -1, 0);
            func_ov004_021e7958(func_ov004_021f01cc);
            return;
        }
        if (selection == 11) {
            func_ov004_021f8be8(6);
        } else {
            func_ov004_021f8be8(14);
        }
    } else if (selection == 13) {
        func_ov004_021f03d4();
        func_ov004_021f8be8(7);
    } else {
        func_ov004_021f8be8(6);
        row = func_ov004_021f0b90(data_ov004_02209620[selection]);
        func_ov004_021f1280(0, 1, row);
        func_ov004_021f0e64();
    }

    func_ov004_021f78b0();
    func_ov004_021e7958(func_ov004_021f1b58);
}
