typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Sprite Sprite;

typedef struct {
    void *task;
    void *unused04;
    void *palette;
    void *maps[2];
    void *background;
    Sprite *icons[7];
    Sprite *cursor;
    void *unused38;
    void *subTask;
    u8 selected;
} NetworkList;

typedef struct {
    u8 unused00[0xc0];
    u8 address[4];
    u8 gateway[4];
    u8 dns[8];
    u8 prefixLength;
    u8 unusedD1[0x1f];
    u8 subnetMask[4];
    u8 slot;
    u8 autoAddress;
    u8 autoDns;
} SettingsPage;

extern const char data_ov004_0220ad70[];
extern u8 data_ov004_02293bc8;
extern NetworkList *data_ov004_02293bd4;
extern int func_02044328(unsigned char *p);
extern void func_0208ff1c(void *a, int b, u32 n);
extern void func_020945f4(void *, u8, unsigned int);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021e3b10(const char *, void (*)(void *, int, u32));
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021e7908(int, int);
extern void func_ov004_021e7944(int, int);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021eeb2c(void);
extern void func_ov004_021ef8e4(void);
extern void func_ov004_021f2b4c(void);
extern void func_ov004_021f50b0(void);
extern void func_ov004_021f5860(void);
extern void func_ov004_021f5d64(void);
extern void func_ov004_021f7284(void);
extern void func_ov004_021f7914(void);
extern void func_ov004_021f85c0(int);
extern SettingsPage *func_ov004_021f8b00(void);
extern void func_ov004_021fdd38(void *);
extern u8 func_ov004_021fed24(int);
extern void func_ov004_021feff8(int);
extern void func_ov004_021ff834(int, unsigned int);
extern void func_ov004_021ff92c(void **ptr);
extern void func_ov004_02200310(Sprite *);
extern void func_ov004_02200aa0(int, void *);

void func_ov004_021f17ec(void) {
    int i;
    u32 selected;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }

    func_ov004_02200aa0(0, data_ov004_02293bd4->task);
    func_ov004_02200aa0(1, data_ov004_02293bd4->subTask);
    for (i = 0; i < 7; i++) {
        func_ov004_02200310(data_ov004_02293bd4->icons[i]);
    }
    if (data_ov004_02293bd4->cursor != 0) {
        func_ov004_02200310(data_ov004_02293bd4->cursor);
    }
    func_ov004_021f7914();
    func_ov004_021feff8(0);
    func_ov004_021e3bb8();
    if (data_ov004_02293bd4->selected != 12) {
        func_ov004_021e37f0();
    }
    func_ov004_021f7284();
    func_ov004_021fdd38(data_ov004_02293bd4->palette);
    for (i = 0; i < 2; i++) {
        func_ov004_021fdd38(data_ov004_02293bd4->maps[i]);
    }
    func_ov004_021e3b10(data_ov004_0220ad70, func_0208ff1c);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x1d);
    *(u32 *)0x04000010 = 0;
    *(u32 *)0x04000018 = 0;
    *(u16 *)0x0400000c = (*(u16 *)0x0400000c & 0x43) | 0xe10;

    selected = data_ov004_02293bd4->selected;
    switch (selected) {
    case 0:
    case 1:
        func_ov004_021e7908(selected, 0);
        func_ov004_021e7944(2, 0);
        func_ov004_021e7958(func_ov004_021eeb2c);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10: {
        int row = selected - 4;
        if (selected >= 9) {
            row -= 2;
        }
        func_ov004_021e7944(2, 0);
        func_ov004_021e7908(row, 0);
        func_ov004_021e7958(func_ov004_021ef8e4);
        break;
    }
    case 11: {
        SettingsPage *page = func_ov004_021f8b00();
        page->prefixLength = func_02044328(page->subnetMask);
        if (page->autoAddress) {
            func_020945f4(page->address, 0, sizeof(page->address));
            func_020945f4(page->gateway, 0, sizeof(page->gateway));
            func_020945f4(page->subnetMask, 0, sizeof(page->subnetMask));
            page->prefixLength = 0;
        }
        if (page->autoDns) {
            func_020945f4(page->dns, 0, sizeof(page->dns));
        }
        func_ov004_021e7944(2, 0);
        func_ov004_021e7908(0, 0);
        func_ov004_021e7958(func_ov004_021f5d64);
        break;
    }
    case 12:
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021f2b4c);
        break;
    case 13:
        if (data_ov004_02293bc8 == 0) {
            func_ov004_021e7944(2, 1);
            func_ov004_021e7958(func_ov004_021f50b0);
        } else {
            func_ov004_021f85c0(func_ov004_021f8b00()->slot);
            func_ov004_021e7944(0, 1);
            func_ov004_021e7958(func_ov004_021f5860);
        }
        break;
    }
    func_ov004_021ff92c((void **)&data_ov004_02293bd4);
}
