typedef unsigned char u8;

typedef struct {
    u8 unused00[0xc0];
    u8 address[4];
    u8 gateway[4];
    u8 dns[2][4];
    u8 prefixLength;
    u8 unusedD1[0x1f];
} SettingsBody;

typedef struct {
    SettingsBody body;
    u8 unusedF0[0x10];
} SettingsPage;

typedef struct {
    SettingsBody body;
    u8 netmask[4];
    u8 index;
    u8 autoAddress;
    u8 autoDns;
} EditSettings;

typedef struct {
    SettingsPage pages[4];
    EditSettings edit;
} WirelessSettings;

extern WirelessSettings *data_ov004_02293c30;
extern u8 data_ov004_022098d8[];
extern int func_020a7440(unsigned char *p0, unsigned char *p1, int count);
extern void func_020442f8(int shift, unsigned char *out);

void func_ov004_021f85c0(int index) {
    WirelessSettings *settings = data_ov004_02293c30;
    SettingsBody *page = &settings->pages[index].body;

    settings->edit.body = *page;
    settings->edit.index = index;
    if (func_020a7440(page->address, data_ov004_022098d8, 4)) {
        data_ov004_02293c30->edit.autoAddress = 0;
    } else {
        data_ov004_02293c30->edit.autoAddress = 1;
    }
    if (func_020a7440(page->dns[0], data_ov004_022098d8, 4) ||
        func_020a7440(page->dns[1], data_ov004_022098d8, 4)) {
        data_ov004_02293c30->edit.autoDns = 0;
    } else {
        data_ov004_02293c30->edit.autoDns = 1;
    }
    func_020442f8(page->prefixLength, data_ov004_02293c30->edit.netmask);
}
