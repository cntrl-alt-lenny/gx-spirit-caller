#include "../game/ov000_story.h"

void Ov000_RunScriptFile(const char *path) {
    Ov000_StartScript(File_Load(path, 4, 0));
    gOv000_Script_StateFromWorkBase.state.fromFile = 1;
}
