typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    void *background;
    void *slotSprites[3];
    void *deleteSprites[3];
    u8 unused1C;
    u8 action;
} ConnectionMenu;

typedef struct {
    u8 unused00[0xe7];
    u8 status;
} SettingsPage;

extern const char data_ov004_0220aee8[];
extern u8 data_ov004_02293bf0;
extern ConnectionMenu *data_ov004_02293bf4;
extern void func_0208ff1c(void *a, int b, u32 n);
extern int func_ov004_021e3650(void);
extern int func_ov004_021e37f0(void);
extern void func_ov004_021e3b10(const char *, void (*)(void *, int, u32));
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021e7908(int, int);
extern void func_ov004_021e7944(int, int);
extern void func_ov004_021e7958(void (*)(void));
extern void func_ov004_021e8f50(void);
extern void func_ov004_021f0190(u8);
extern void func_ov004_021f26e8(void);
extern void func_ov004_021f5860(void);
extern void func_ov004_021f69b8(void);
extern SettingsPage *func_ov004_021f8b00(void);
extern int func_ov004_021f8d70(void);
extern void func_ov004_021fdd38(void *);
extern void func_ov004_021fe484(void *);
extern u8 func_ov004_021fed24(int);
extern void func_ov004_021ff834(int, unsigned int);
extern void func_ov004_021ff92c(void **ptr);

void func_ov004_021f4880(void) {
    u32 i;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    if (func_ov004_021f8d70() == 0) {
        return;
    }
    if (func_ov004_021e3650() == 0) {
        return;
    }

    for (i = 0; i < 3; i++) {
        if (data_ov004_02293bf4->slotSprites[i]) {
            func_ov004_021fe484(data_ov004_02293bf4->slotSprites[i]);
        }
    }
    for (i = 0; i < 3; i++) {
        if (data_ov004_02293bf4->deleteSprites[i]) {
            func_ov004_021fe484(data_ov004_02293bf4->deleteSprites[i]);
        }
    }

    func_ov004_021e3bb8();
    func_ov004_021e37f0();
    func_ov004_021fdd38(data_ov004_02293bf4->background);
    func_ov004_021e3b10(data_ov004_0220aee8, func_0208ff1c);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x14);

    if (data_ov004_02293bf4->action == 2) {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7958(func_ov004_021e8f50);
    } else {
        switch (data_ov004_02293bf0) {
        case 0:
        case 1:
        case 2:
            func_ov004_021e7944(2, 0);
            if (func_ov004_021f8b00()->status == 0xff) {
                func_ov004_021e7958(func_ov004_021f5860);
            } else {
                func_ov004_021e7908(0, 0);
                func_ov004_021f0190(0);
                func_ov004_021e7958(func_ov004_021f26e8);
            }
            break;
        case 3:
            func_ov004_021e7944(2, 1);
            func_ov004_021e7958(func_ov004_021f69b8);
            break;
        }
    }
    func_ov004_021ff92c((void **)&data_ov004_02293bf4);
}
