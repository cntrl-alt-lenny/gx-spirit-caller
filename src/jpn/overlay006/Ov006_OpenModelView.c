#include "../game/ov006_core.h"

extern const u32 data_020fd390[];               /* the script */

int Ov006_OpenModelView(ModelView *view) {
    Script_Start(view->script = Script_Open(data_020fd390));
    Script_SetSharedValue(4, gSave.language);
    Ov006_LoadModelBackground(view);
    return 1;
}
