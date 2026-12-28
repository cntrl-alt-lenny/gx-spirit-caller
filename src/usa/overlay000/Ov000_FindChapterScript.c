/* Writes the path of a script of the story, /BSC/CHcc_p_s.bysc: the three numbers are the low bytes
 * of `number`. When there is no such file, it is a script for places where nothing happens. */
#include <nitro/os_format.h>

#include "../game/ov000_story.h"

int Ov000_FindChapterScript(char *path, int number) {
    /* The paths are padded to whole words. */
    OS_SPrintf(path, "/BSC/CH%02d_%d_%d.bysc\0", (number & 0xff0000) >> 16,
        (number & 0xff00) >> 8, number & 0xff);
    if (File_Exists(path)) {
        return 1;
    }
    OS_SPrintf(path, "/BSC/%s", "SYSMSG_ACDM_NO_EVENT.bysc\0\0");
    return 0;
}
