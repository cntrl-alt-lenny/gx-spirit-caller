typedef unsigned char u8;

typedef struct {
    u8 unk_00[0xf4];
    u8 unk_f4;
} ConnectionSettings;

typedef struct {
    int unk_00;
    int unk_04;
    u8 unk_08;
    u8 unk_09;
    u8 unk_0a;
    u8 unk_0b;
} Params;

extern Params data_ov004_02209868;
extern ConnectionSettings *func_ov004_021f8b00(void);
extern void Copy32(void *src, void *dst, int size);
extern void func_ov004_021e78e0(int *status, int *linkType);
/* declared without parameters: the original passes only the buffer */
extern int func_0203cd38();
extern void func_02093bfc(void);
extern void func_0203cb0c(int arg0, void *arg1);
extern void func_ov004_021f59b4(int a, u8 *b);
extern void *func_ov004_02200b60(int list, void (*func)(int, u8 *), u8 *arg, int priority);

void func_ov004_021f5c08(void) {
    ConnectionSettings *settings = func_ov004_021f8b00();
    int linkType;
    Params params;

    Copy32(&data_ov004_02209868, &params, sizeof(params));
    func_ov004_021e78e0(0, &linkType);
    if (linkType == 2) {
        params.unk_0a = 4;
    } else {
        params.unk_0a = settings->unk_f4 + 1;
    }
    if (func_0203cd38(&params) == 0) {
        func_02093bfc();
    }
    if (linkType == 0) {
        func_0203cb0c(settings->unk_f4, settings);
    }
    func_ov004_02200b60(0, func_ov004_021f59b4, 0, 0x78);
}
