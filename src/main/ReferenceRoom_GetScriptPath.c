#include "game/scene_random.h"
#include "game/data_strings.h"

#include <nitro/os_format.h>

#include "game/script_names.h"

/* The scripts of the reference room start at 10. Number 14 has three forms, chosen by chance. */
void ReferenceRoom_GetScriptPath(int script, char *path) {
    ReferenceRoomNames table = gReferenceRoomScriptNames;

    if (script == 14) {
        OS_SPrintf(path, gKabayamaScriptPathFormat, table.a[script - 10], Random_Below(3) + 1);
    } else {
        OS_SPrintf(path, gReferenceRoomScriptFormat, table.a[script - 10]);
    }
}
