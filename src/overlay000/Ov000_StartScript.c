/* Runs a script that is in memory; the memory belongs to the scripts from now on. */
#include "game/ov000_story.h"

void Ov000_StartScript(void *code) {
    Script *script = &gOv000_Script;
    int variant, picture, partOfDay, effect;

    /* The frame of the main program: its return address is 0, which ends the script. */
    gOv000_ScriptWork.stack[0] = 0;
    gOv000_ScriptWork.stack[1] = 0;
    gOv000_Script_StateFromWorkBase.state.bases[0] = 0;
    if (!code) {
        return;
    }
    Ov000_FreeScript();
    script->state.code = code;
    script->state.isDone = 0;
    script->state.isPaused = 0;
    script->state.sp = 0;
    script->state.pc = 0;
    script->state.unk1f6c = 0;
    script->state.unk1f7c_12 = 0;
    script->state.brightTo = 0;
    script->state.blendTo = 16;
    Ov000_GetBackground(&variant, &picture, &partOfDay, &effect);
    script->state.firstVariant = variant;
    script->state.firstPicture = picture;
    script->state.firstPartOfDay = partOfDay;
    script->state.firstEffect = effect;
    script->state.firstMusic = gSharedState.music;
    Ov000_SetNameColour(NAME_COLOUR);
    Ov000_CloseMenu();
}
