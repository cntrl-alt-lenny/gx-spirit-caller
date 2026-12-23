/* func_ov004_021f26e8: open the manual connection settings screen. Allocates
 * its work area, loads the graphics, shows the title, the scroll bar and the
 * text canvas, creates the sprites (with a logo when the connection was set up
 * automatically) and adds the tasks that run the screen. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 unk_00[0x40];
    char ssid[0x80];
    u8 ip[4];
    u8 gateway[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 unk_d0[0x16];
    u8 wepMode : 2;
    u8 wepFormat : 6;
    u8 setupType;
    u8 unk_e8[8];
    u8 netmask[4];
    u8 slot;
    u8 autoIp;
    u8 autoDns;
} ConnectionSettings;

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 charNo : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

typedef struct BgText BgText;

typedef struct {
    void *timerTask;
    u8 timers[4];
    void *files[3];
    BgText *text;
    Sprite *sprites[7];
    Sprite *logo;
    void *unk_38;
    void *scrollTask;
    u8 unk_40[2];
    u8 unk_42;
    u8 autoDns;
    u8 scrolled;
} ScreenWork;

extern const signed char data_ov004_022095e8[];
extern const u8 data_ov004_0220963c[];
extern u8 data_ov004_02293bc8;
extern u16 data_ov004_02293bd0;
extern ScreenWork *data_ov004_02293bd4;

extern int func_ov004_021e3834(int message, int icon, int number);
extern void func_ov004_021e3ac0(int visible);
extern void func_ov004_021e3e28(void);
extern u8 func_ov004_021e78d0(void);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021f0378(int unused, u8 *arg);
extern void func_ov004_021f085c(void);
extern void func_ov004_021f0944(int unused, u8 *arg);
extern void func_ov004_021f1728(void);
extern void func_ov004_021f241c(void);
extern void func_ov004_021f2478(void);
extern void func_ov004_021f24d0(void);
extern void func_ov004_021f7954(int type, int height, int x, int y, int position);
extern ConnectionSettings *func_ov004_021f8b00(void);
extern Sprite *func_ov004_021fe7f0(int engine, int cell);
extern BgText *func_ov004_021ff18c(int engine, int font);
extern void *func_ov004_021ff97c(u32 size, int align);
extern void *func_ov004_02200b60(int list, void (*func)(int, u8 *), u8 *arg, int priority);

void func_ov004_021f26e8(void) {
    ConnectionSettings *settings = func_ov004_021f8b00();
    int i;

    data_ov004_02293bd4 = func_ov004_021ff97c(sizeof(ScreenWork), 4);
    data_ov004_02293bd4->autoDns = settings->autoDns;
    data_ov004_02293bd4->unk_42 = 12;

    func_ov004_021f2478();
    func_ov004_021f24d0();
    if (data_ov004_02293bc8 == 0) {
        func_ov004_021e3834(0x30, data_ov004_022095e8[func_ov004_021e78d0()], settings->slot + 1);
    } else {
        func_ov004_021e3834(0x45, -1, 0);
    }
    func_ov004_021e3ac0(1);
    func_ov004_021e3e28();
    func_ov004_021f7954(2, 0x55, 0xf1, 0x41, data_ov004_02293bd0 * 55 / 145);

    data_ov004_02293bd4->text = func_ov004_021ff18c(0, 1);
    for (i = 0; i < 7; i++) {
        data_ov004_02293bd4->sprites[i] = func_ov004_021fe7f0(0, data_ov004_0220963c[1]);
    }

    switch (settings->setupType) {
    case 1:
        data_ov004_02293bd4->logo = func_ov004_021fe7f0(0, 0x50);
        data_ov004_02293bd4->logo->priority = 3;
        break;
    case 2:
        data_ov004_02293bd4->logo = func_ov004_021fe7f0(0, 0x51);
        data_ov004_02293bd4->logo->priority = 3;
        break;
    }

    data_ov004_02293bd4->scrollTask = func_ov004_02200b60(1, func_ov004_021f0944, 0, 110);
    data_ov004_02293bd4->timerTask = func_ov004_02200b60(0, func_ov004_021f0378, 0, 120);
    func_ov004_021f1728();
    func_ov004_021f085c();
    func_ov004_021e7958(func_ov004_021f241c);
}
