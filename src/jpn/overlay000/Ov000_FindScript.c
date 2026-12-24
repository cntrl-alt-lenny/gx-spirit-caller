/* As Ov000_FindDuelistScript, for all kinds of scripts: those from SCRIPT_FASTINP on do not depend
 * on the chapter. */
#include <nitro/os_format.h>

#include "../game/ov000_story.h"

int Ov000_FindScript(char *path, int chapter, int part, int duelist, int kind) {
    if (kind >= SCRIPT_FASTINP) {
        OS_SPrintf(path, gOv000_PlainScriptFormat, duelist, gOv000_ScriptNames[kind]);
        return File_Exists(path);
    }
    return Ov000_FindDuelistScript(path, chapter, part, duelist, kind);
}
