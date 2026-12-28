#include "../game/ov006_core.h"

extern const u32 gModelViewScript[];               /* the script */

int Ov006_OpenModelView(ModelView *view) {
    Script_Start(view->script = Script_Open(gModelViewScript));
    Script_SetSharedValue(4, gSave.language);
    Ov006_LoadModelBackground(view);
    return 1;
}
