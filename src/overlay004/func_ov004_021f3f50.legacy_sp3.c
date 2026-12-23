typedef struct {
    unsigned char pad_00[0x28];
    unsigned char unk_28;
    unsigned char pad_29;
} Entry;

extern unsigned char data_ov004_02293be8;
extern unsigned short data_ov004_02293bec;
extern int func_ov004_021f8b84(void);
extern int func_ov004_021f7cd8(Entry **list);
extern void func_ov004_021fa898(int a, int b, int c, int d, int e);
extern void func_ov004_021f8be8(int a);
extern void func_ov004_021e3620(void);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f3d44(void);
extern void func_ov004_021f3ebc(void);

void func_ov004_021f3f50(void) {
    Entry *list;
    int count;
    int i;

    data_ov004_02293bec++;
    if (data_ov004_02293bec < 300) {
        return;
    }
    func_ov004_021f8b84();
    count = func_ov004_021f7cd8(&list);
    if (count == 0) {
        data_ov004_02293be8 = 2;
        func_ov004_021fa898(0xf, 1, 1, -1, 0);
        func_ov004_021f8be8(0x12);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f3d44);
        return;
    }
    for (i = 0; i < count; i++) {
        if (list[i].unk_28 != 2) {
            break;
        }
    }
    if (i == count) {
        data_ov004_02293be8 = 3;
        func_ov004_021fa898(0xe, 1, 1, -1, 0);
        func_ov004_021f8be8(0x12);
        func_ov004_021e3620();
        func_ov004_021e7958(func_ov004_021f3d44);
        return;
    }
    data_ov004_02293be8 = 1;
    func_ov004_021f8be8(0xf);
    func_ov004_021e7958(func_ov004_021f3ebc);
}
