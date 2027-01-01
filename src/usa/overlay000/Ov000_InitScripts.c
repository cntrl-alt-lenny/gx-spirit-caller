/* Starts the scripts: empties their state, loads their texts, and gives the names of cards and
 * packs their memory. */
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_InitScripts(void) {
    Fill32(0, &gOv000_Script, sizeof(Script));
    Ov000_LoadScriptTexts(gSave.language);
    Ov000_InitPortraits();
    CardData_SetWork(&gOv000_CardDataWork);
    PackText_SetWork(&gOv000_PackNamesWork);
    gOv000_Script_StateFromWorkBase.state.isDone = 1;
}
