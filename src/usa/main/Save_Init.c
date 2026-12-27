#include "../game/save_io.h"

extern int Save_CheckBackup(void);

void Save_Init(void) {
    gSaveState.data.language = Save_GetConsoleLanguage();
    Save_CheckBackup();
    Save_ResetData();
}
