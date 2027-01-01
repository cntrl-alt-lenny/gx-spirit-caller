#include "game/ov006_core.h"

/* This page has only one picture. */
int Ov006_UpdatePackBackground(PackPage *page) {
    if (page->list != 0) {
        ScriptObject_SetValue(Script_FindObject(page->list, OBJECT_BACKGROUND, 0), VALUE_FLAGS,
            OBJECT_SHOWN | 0x800);
        Script_SetSharedValue(SHARED_PICTURE, 0);
    }
    return 1;
}
