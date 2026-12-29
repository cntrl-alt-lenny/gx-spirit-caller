#include "../game/save_io.h"

void Save_Init(void) {
    SAVE_STATE.data.language = Save_GetConsoleLanguage();
    Save_CheckBackup();
    Save_ResetData();
}
