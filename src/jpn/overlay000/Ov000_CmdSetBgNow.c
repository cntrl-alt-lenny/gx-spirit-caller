/* SetBgNow(): fades to the picture of the place where the player is on the map. */
#include "../game/ov000_story.h"

int Ov000_CmdSetBgNow(int *args) {
    int place, area;
    int picture = Ov011_GetMapLocationPicture(&place, &area);
    int variant = Scene_GetDefaultBgVariant(place, area);

    Ov000_ChangeBackground(variant, picture, SysWork_GetPartOfDay());
    return 1;
}
