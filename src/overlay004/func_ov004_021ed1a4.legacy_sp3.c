typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u8 info[0x28];
    u8 status;
    u8 flags;
} Network;

typedef struct Sprite Sprite;

typedef struct {
    Network *networks;
    void *palette;
    void *map;
    void *background;
    Sprite *icons[5];
    Sprite *indicators[5];
    void *busy;
    void *task;
    u8 unused40[0x12];
    u8 selected;
    u8 count;
    u8 confirmed;
} NetworkList;

typedef struct {
    u8 unused00[0xf4];
    u8 slot;
} SettingsPage;

extern u8 data_ov004_02293bac;
extern NetworkList *data_ov004_02293bb4;
extern int func_ov004_021e3650(void);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021e7908(int, int);
extern void func_ov004_021e7944(int, int);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021eeb2c(void);
extern void func_ov004_021f423c(void);
extern void func_ov004_021f5860(void);
extern void func_ov004_021f6318(void);
extern void func_ov004_021f7284(void);
extern void func_ov004_021f7914(void);
extern void func_ov004_021f7f0c(void);
extern void func_ov004_021f85c0(int);
extern void func_ov004_021f8aa0(const Network *);
extern SettingsPage *func_ov004_021f8b00(void);
extern void func_ov004_021fdd38(void *);
extern u8 func_ov004_021fed24(int);
extern void func_ov004_021ff024(void *);
extern void func_ov004_021ff834(int, unsigned int);
extern void func_ov004_021ff92c(void **ptr);
extern void func_ov004_02200310(Sprite *);
extern void func_ov004_02200aa0(int, void *);

void func_ov004_021ed1a4(void) {
    int i;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }

    func_ov004_02200aa0(1, data_ov004_02293bb4->task);
    for (i = 0; i < 5; i++) {
        if (data_ov004_02293bb4->icons[i] != 0) {
            func_ov004_02200310(data_ov004_02293bb4->icons[i]);
        }
        if (data_ov004_02293bb4->indicators[i] != 0) {
            func_ov004_02200310(data_ov004_02293bb4->indicators[i]);
        }
    }
    func_ov004_021ff024(data_ov004_02293bb4->background);
    func_ov004_021f7914();
    func_ov004_021e3bb8();
    func_ov004_021e37f0();
    func_ov004_021f7284();
    func_ov004_021fdd38(data_ov004_02293bb4->palette);
    func_ov004_021fdd38(data_ov004_02293bb4->map);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x1d);
    *(u32 *)0x04000010 = 0;
    *(u32 *)0x04000018 = 0;

    if (data_ov004_02293bb4->confirmed == 0) {
        func_ov004_021f7f0c();
        func_ov004_021f85c0(func_ov004_021f8b00()->slot);
        func_ov004_021e7944(2, 0);
        func_ov004_021e7958(func_ov004_021f5860);
    } else if (data_ov004_02293bac == 4) {
        func_ov004_021f7f0c();
        func_ov004_021e7944(0, 1);
        func_ov004_021e7958(func_ov004_021f423c);
    } else {
        func_ov004_021f8aa0(&data_ov004_02293bb4->networks[data_ov004_02293bb4->selected]);
        func_ov004_021e7944(0, 0);
        if (data_ov004_02293bb4->networks[data_ov004_02293bb4->selected].status != 0) {
            func_ov004_021e7944(0, 1);
            func_ov004_021e7908(1, 1);
            func_ov004_021e7958(func_ov004_021eeb2c);
        } else {
            func_ov004_021e7944(0, 1);
            func_ov004_021e7908(0, 1);
            func_ov004_021e7958(func_ov004_021f6318);
        }
    }
    func_ov004_021ff92c((void **)&data_ov004_02293bb4);
}
