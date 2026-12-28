#include "../game/script_objects.h"

/* Called by the load queue when the load of a mesh is done: texture, palette or both. */
void Script_FinishModelLoad(void *arg) {
    ScriptModel *model = arg;

    model->loading = 0;
}
