/* Writes the path of a script of a duelist: that of the last chapter and part with new ones, up to
 * now. Answers whether there is one. */
#include <nitro/os_format.h>

#include "../game/ov000_story.h"

int Ov000_FindDuelistScript(char *path, int chapter, int part, int duelist, int kind) {
    int now = chapter * 100 + part;
    int found = 0;
    const u16 *chapters = gOv000_DuelistChapters[duelist - 1];
    int i;
    int last;

    for (i = 0; chapters[i] != 0 && chapters[i] <= now; i++) {
    }
    if (i > 0) {
        last = chapters[i - 1];
        if (last != 0) {
            OS_SPrintf(path, gOv000_DuelistScriptFormat, duelist, last, gOv000_ScriptNames[kind]);
            found = File_Exists(path);
        }
    }
    return found;
}
