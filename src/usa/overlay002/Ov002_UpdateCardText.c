#include "../game/ov002_view.h"
#include "../game/script_player.h"

extern int CardText_Update(void);
extern int CardText_IsEnabled(void);

void Ov002_UpdateCardText(Ov002CardText *view) {
    void *handle;

    if (CardText_Update() == 0) {
        return;
    }
    handle = Script_FindObject(view->script, 3, 0);
    ScriptObject_SetValue(handle, 0, CardText_IsEnabled() != 0);
}
