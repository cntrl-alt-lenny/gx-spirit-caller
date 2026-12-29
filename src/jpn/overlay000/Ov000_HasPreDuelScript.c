/* Does the duelist have a script for before a duel? */
#include "../game/ov000_story.h"

int Ov000_HasPreDuelScript(int chapter, int part, int duelist, int unused) {
    char path[36];

    return Ov000_FindDuelistScript(path, chapter, part, duelist, SCRIPT_BEBTL);
}
