#include <nitro/os_format.h>

#include "../game/ov000_story.h"

char gOv000_ScriptFormat[16] = "/BSC/%s.bysc";

void *Ov000_LoadScriptByName(const char *name) {
    char path[32];

    OS_SPrintf(path, gOv000_ScriptFormat, name);
    return File_Load(path, 4, 0);
}
