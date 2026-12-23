typedef struct {
    unsigned char unk_00[0x1d];
    unsigned char mode;
} Settings;

typedef struct {
    unsigned char unk_00[0xe7];
    unsigned char unk_e7;
} Profile;

extern Settings *data_ov004_02293bf4;
extern unsigned char data_ov004_02293bf0;

extern int func_ov004_021fed24(int kind);
extern Profile *func_ov004_021f8b00(void);
extern void func_ov004_021e36c4(void);
extern void func_ov004_021fec44(int a, int b, int c, int d);
extern void func_ov004_021e7958(void (*callback)(void));
extern void func_ov004_021f4880(void);

void func_ov004_021f4a40(void) {
    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (data_ov004_02293bf4->mode == 1) {
        if (data_ov004_02293bf0 == 3 || func_ov004_021f8b00()->unk_e7 != 0xff) {
            func_ov004_021e36c4();
        }
    }
    func_ov004_021fec44(3, 1, 1, 8);
    func_ov004_021fec44(3, 0, 0x14, 8);
    func_ov004_021e7958(func_ov004_021f4880);
}
