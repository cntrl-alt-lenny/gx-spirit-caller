#include "../game/ov002_view.h"

extern int CardText_Update(void);
extern void *Script_FindObject(void *script, int type, int index);
extern int func_0202c94c(void);
extern void ScriptObject_SetValue(void *object, int index, int value);

void Ov002_UpdateCardText(Ov002CardText *view) {
    void *handle;

    if (CardText_Update() == 0) {
        return;
    }
    handle = Script_FindObject(view->script, 3, 0);
    ScriptObject_SetValue(handle, 0, func_0202c94c() != 0);
}
