/* Writes the path of a script of the story, /BSC/CHcc_p_s.bysc: the three numbers are the low bytes
 * of `number`. When there is no such file, it is a script for places where nothing happens. */
#include <nitro/os_format.h>

#include "../game/ov000_story.h"

int Ov000_FindChapterScript(char *path, int number) {
    OS_SPrintf(path, gOv000_ChapterScriptFormat, (number & 0xff0000) >> 16,
        (number & 0xff00) >> 8, number & 0xff);
    if (File_Exists(path)) {
        return 1;
    }
    OS_SPrintf(path, gOv000_ScriptFolderFormat, gOv000_NoEventScript);
    return 0;
}
