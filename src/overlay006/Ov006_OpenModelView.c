#include "game/ov006_core.h"
#include "game/script_lists.h"

int Ov006_OpenModelView(ModelView *view) {
    Script_Start(view->script = Script_Open(gModelViewScript.words));
    Script_SetSharedValue(SHARED_LANGUAGE, gSave.language);
    Ov006_LoadModelBackground(view);
    return 1;
}
