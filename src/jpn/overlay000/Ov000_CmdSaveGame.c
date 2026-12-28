/* SaveGame(): waits for the end of the text, then saves. If Save_CheckBackup finds the saved data
 * wrong, the scene ends with an error message. */
#include "../game/ov000_story.h"

extern int Save_CheckBackup(void);
/* The read error handler has no return value. */
extern void Scene_SetFunction(void (*scene)(void));
extern void ErrorScreen_HaltOnRead(void);
extern int Save_Write(void);                 /* writes; 1: without an error */

int Ov000_CmdSaveGame(int *args) {
    Script *script = &gOv000_Script;

    if (Ov000_HasTextLeft()) {
        return 0;
    }
    if (!Save_CheckBackup()) {
        Scene_SetFunction(ErrorScreen_HaltOnRead);
    }
    script->state.isSaved = Save_Write();
    return 1;
}
