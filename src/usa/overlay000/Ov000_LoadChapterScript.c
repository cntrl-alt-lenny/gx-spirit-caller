#include "../game/ov000_story.h"

void *Ov000_LoadChapterScript(int number) {
    char path[36];

    Ov000_FindChapterScript(path, number);
    return File_Load(path, 4, 0);
}
