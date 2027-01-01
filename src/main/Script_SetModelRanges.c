#include "game/object3d.h"
#include "game/script_tables.h"
#include "game/script_objects.h"

int Script_SetModelRanges(int *arg) {
    int i;
    int sum = 0;
    ScriptIdRange *entry = gScriptModelRanges.ids;

    for (i = 0; i < 3; i++) {
        short t;

        entry->first = sum;
        entry->count = arg[i];
        t = entry->count;
        sum += t;
        if (i == 0) {
            gObject3dState.firstPolygonId = entry->first;
            gObject3dState_FirstRangeCount = t;
        }
        entry++;
    }
    return 1;
}
