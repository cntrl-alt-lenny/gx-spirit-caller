#include "../game/script_objects.h"

/* Called by the load queue when the load of a background is done: tiles, palette or both. */
void Script_FinishBackgroundLoad(void *arg) {
    ScriptBackground *background = arg;

    background->loading = 0;
}
