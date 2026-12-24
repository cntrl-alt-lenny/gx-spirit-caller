#include <nitro/mi.h>

extern void SysWork_Init(void);
extern int Save_GetConsoleLanguage(void);
extern void Save_SetOwnerName(void);
extern void Save_SetStarterDeck(void);
extern void Mail_ResetOpen(void);
extern void Mail_SendSpecial(int mode);
extern void func_02007f38(void);

extern char gSave[];
extern char gSaveState[];
extern char data_02105f3c[];

typedef struct {
    char pad_0[0x62];
    short field_62;
    char pad_64[0x68 - 0x64];
    short field_68;
} T0210593c;

extern T0210593c data_0210593c;

void Save_ResetData(void) {
    unsigned int v;

    MI_CpuFill8(gSave, 0, 0x1b0c);
    SysWork_Init();

    data_0210593c.field_62 = 1;
    data_0210593c.field_68 = 1;
    *(int *)(gSaveState + 0xa70) = 500;

    v = Save_GetConsoleLanguage();
    *(unsigned int *)(gSaveState + 0x14) =
        (*(unsigned int *)(gSaveState + 0x14) & ~7) | (v & 7);

    Save_SetOwnerName();

    *(int *)(data_02105f3c + 0x858) = -1;

    Save_SetStarterDeck();
    Mail_ResetOpen();
    Mail_SendSpecial(2);
    Mail_SendSpecial(1);
    Mail_SendSpecial(0);
    func_02007f38();
}
