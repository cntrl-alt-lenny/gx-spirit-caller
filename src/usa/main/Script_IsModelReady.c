#include "../game/script_views.h"
#include "../game/script_objects.h"

int Script_IsModelReady(ScriptModel *model) {
    if (model->active && model->visible) {
        return Script_IsModelBusy(model) == 0;
    }
    return 0;
}
