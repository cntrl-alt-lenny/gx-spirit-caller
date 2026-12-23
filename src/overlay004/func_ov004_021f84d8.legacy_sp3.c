typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unused00[0xc0];
    u8 address[4];
    u8 gateway[4];
    u8 dns[8];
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
extern int func_02044328(unsigned char *p);
extern void func_020945f4(void *, u8, unsigned int);
extern void func_02094688(void *src, void *dst, unsigned int size);
extern void func_ov004_021f8034(int index);

void func_ov004_021f84d8(void) {
    EditSettings *edit = &data_ov004_02293c30->edit;
    SettingsBody *page = &data_ov004_02293c30->pages[edit->index].body;

    *page = edit->body;
    if (edit->autoAddress) {
        func_020945f4(page->address, 0, 4);
        func_020945f4(page->gateway, 0, 4);
        page->prefixLength = 0;
    } else {
        func_02094688(edit->body.address, page->address, 4);
        func_02094688(edit->body.gateway, page->gateway, 4);
        page->prefixLength = func_02044328(edit->netmask);
    }
    if (edit->autoDns) {
        func_020945f4(page->dns, 0, 8);
    } else {
        func_02094688(edit->body.dns, page->dns, 8);
    }
    func_ov004_021f8034(edit->index);
}
