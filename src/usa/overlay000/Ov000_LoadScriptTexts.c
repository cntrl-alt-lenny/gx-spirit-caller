/* Loads the texts of the scripts in a language. The packed file is asked for with "%s" still in its
 * name, so probably it is never found, and the other one is taken. */
#include <nitro/os_format.h>

#include "../game/ov000_story.h"

void Ov000_LoadScriptTexts(int language) {
    const char *name;
    char offsetsPath[32];
    char packedPath[32];
    char textsPath[32];

    Ov000_FreeScriptTexts();
    name = gLanguageSuffixes[language];
    OS_SPrintf(offsetsPath, gOv000_TextOffsetsFormat, name);
    gOv000_ScriptTexts.offsets = File_Load(offsetsPath, 4, 0);
    if (File_Exists(gOv000_PackedTextsFormat)) {
        OS_SPrintf(packedPath, gOv000_PackedTextsFormat, name);
        gOv000_ScriptTexts.texts = File_Load(packedPath, 4, 0);
    } else {
        OS_SPrintf(textsPath, gOv000_TextsFormat, name);
        gOv000_ScriptTexts.texts = File_Load(textsPath, 4, 0);
    }
}
