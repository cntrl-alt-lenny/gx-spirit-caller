/* Loads the texts of the scripts in a language. The packed file is asked for with "%s" still in its
 * name, a mistake of the original: it is never found, and the other one is taken. */
#include <nitro/os_format.h>

#include "game/ov000_story.h"

/* The paths are padded to whole words. File_Exists and OS_SPrintf share the packed path. */
#pragma dont_reuse_strings off
void Ov000_LoadScriptTexts(int language) {
    const char *name;
    char offsetsPath[32];
    char packedPath[32];
    char textsPath[32];

    Ov000_FreeScriptTexts();
    name = gLanguageSuffixes[language]; /* "JPN", "ENG", ... for the paths */
    OS_SPrintf(offsetsPath, "BSC/SCR_Indx%s.bin\0", name);
    gOv000_ScriptTexts.offsets = File_Load(offsetsPath, 4, 0);
    if (File_Exists("BSC/SCR_Text%s.LZ.bin\0\0")) {
        OS_SPrintf(packedPath, "BSC/SCR_Text%s.LZ.bin\0\0", name);
        gOv000_ScriptTexts.texts = File_Load(packedPath, 4, 0);
    } else {
        /* The last path also finishes the 32-byte alignment of the overlay. */
        OS_SPrintf(textsPath, "BSC/SCR_Text%s.bin\0\0\0\0\0", name);
        gOv000_ScriptTexts.texts = File_Load(textsPath, 4, 0);
    }
}
