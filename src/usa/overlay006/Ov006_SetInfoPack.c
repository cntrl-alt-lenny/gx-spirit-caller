#include "../game/ov006_core.h"

extern char gOv006_PathPackPicture[];           /* %d is the pack */
extern char gOv006_PathPackPictureE[];

/* again: also when the pack is the same. */
int Ov006_SetInfoPack(PackInfo *info, int pack, int again) {
    void *object;

    if (pack != info->pack || again != 0) {
        info->pack = pack;
        Ov006_DrawInfoPackName(info);
        Ov006_DrawInfoPercent(info);
        Ov006_DrawInfoPackText(info, 0);
        if (info->script == 0) {
            return 1;
        }
        {
            int flags = info->pack != 0 ? OBJECT_SHOWN : 0;

            ScriptObject_SetValue(Script_FindObject(info->script, OBJECT_3D, 1), VALUE_FLAGS, flags);
        }
        if (info->pack != 0) {
            object = Script_FindObject(info->script, OBJECT_3D, 2);
            ScriptObject_SetValue(object, VALUE_PICTURE, 0);
            ScriptObject_SetValue(object, VALUE_FLAGS, OBJECT_SHOWN | 0x200);
            sprintf(info->picturePath,
                gSharedState.version == 0 ? gOv006_PathPackPicture : gOv006_PathPackPictureE, info->pack);
        }
    }
    return 1;
}
