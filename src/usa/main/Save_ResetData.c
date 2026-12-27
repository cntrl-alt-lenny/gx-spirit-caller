#include "../game/save_io.h"

extern void SysWork_Init(void);
extern void Save_SetOwnerName(void);
extern void Save_SetStarterDeck(void);
extern void Mail_ResetOpen(void);
extern void Mail_SendSpecial(int index);
extern void Save_ResetFlags(void);

/* These labels address parts of gSave from different bases. */
extern struct {
    char pad00[0x62];
    short level;
    char pad64[4];
    short wifiLevel;
} data_0210585c;
extern struct {
    char pad00[0x858];
    int shopDay;
} data_02105e5c;

void Save_ResetData(void) {
    unsigned int language;

    MI_CpuFill8(&gSave, 0, SAVE_BYTES);
    SysWork_Init();

    data_0210585c.level = 1;
    data_0210585c.wifiLevel = 1;
    gSaveState.data.points = 500;

    language = Save_GetConsoleLanguage();
    gSaveState.data.language = language;

    Save_SetOwnerName();

    data_02105e5c.shopDay = -1;

    Save_SetStarterDeck();
    Mail_ResetOpen();
    Mail_SendSpecial(2);
    Mail_SendSpecial(1);
    Mail_SendSpecial(0);
    Save_ResetFlags();
}
