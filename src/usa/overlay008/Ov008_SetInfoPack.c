#include "../game/ov008_core.h"

/* Changes the pack on the upper screen: its name, its text and its picture. Nothing happens when it
 * is there already, but for `always`. */
void Ov008_SetInfoPack(int pack, int always) {
    void *object;

    if (pack == gOv008_InfoPointer->pack && always == 0) {
        return;
    }
    gOv008_InfoPointer->pack = pack;
    Ov008_DrawPackName();
    Ov008_StartPackText(0);
    Ov008_DrawPercent();

    object = (void *)Script_FindObject(gOv008_InfoPointer->picture, OBJECT_3D, 2);
    ScriptObject_SetValue(object, VALUE_PICTURE, PATH_PICTURE);
    ScriptObject_SetValue(object, VALUE_FLAGS, 0x41);
    if (gSharedState.version == 0) {
        OS_SPrintf(gOv008_InfoPointer->path, gOv008_PathPackTextureJapanese,
            gOv008_InfoPointer->pack);
    } else {
        OS_SPrintf(gOv008_InfoPointer->path, gOv008_PathPackTexture, gOv008_InfoPointer->pack);
    }
}
