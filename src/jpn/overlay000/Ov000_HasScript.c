#include "../game/ov000_story.h"

int Ov000_HasScript(int chapter, int part, int duelist, int kind) {
    char path[36];

    return Ov000_FindScript(path, chapter, part, duelist, kind);
}
