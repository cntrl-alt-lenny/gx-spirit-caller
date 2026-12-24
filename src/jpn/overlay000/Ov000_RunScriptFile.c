#include "../game/ov000_story.h"

void Ov000_RunScriptFile(const char *path) {
    Ov000_StartScript(File_Load(path, 4, 0));
    data_ov000_021c8b60.state.fromFile = 1;
}
