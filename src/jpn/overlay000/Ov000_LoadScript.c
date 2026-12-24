#include "../game/ov000_story.h"

void *Ov000_LoadScript(int chapter, int part, int duelist, int kind) {
    char path[36];

    path[0] = 0;
    if (!Ov000_FindScript(path, chapter, part, duelist, kind)) {
        return 0;
    }
    return File_Load(path, 4, 0);
}
