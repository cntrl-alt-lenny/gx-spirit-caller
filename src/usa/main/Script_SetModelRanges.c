#include "../game/object3d.h"
#include "../game/script_tables.h"
#include "../game/script_objects.h"

typedef short s16;

int Script_SetModelRanges(int *arg) {
    int i;
    int sum = 0;
    ScriptIdRange *entry = gScriptModelRanges.ids;

    for (i = 0; i < 3; i++) {
        s16 t;

        entry->first = sum;
        entry->count = arg[i];
        t = entry->count; /* ldrsh, reused for sum and aee store */
        sum += t;
        if (i == 0) {
            gObject3dState.firstPolygonId = entry->first; /* fresh ldrsh of .first (=0) */
            gObject3dState_FirstRangeCount = t;
        }
        entry++;
    }
    return 1;
}
