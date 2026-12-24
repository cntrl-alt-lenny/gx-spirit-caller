/* SetBg(variant, picture, part of the day): fades to another picture. -1 stands for variant 1, for
 * the picture of the room or of the map itself, and for the part of the day that it is now. */
#include "../game/ov000_story.h"

int Ov000_CmdSetBg(int *args) {
    Script *script = &gOv000_Script;
    int partOfDay = args[2];
    int variant = args[0];

    if (partOfDay == -1) {
        partOfDay = SysWork_GetPartOfDay();
    }
    if (args[0] == -1) {
        variant = 1;
    }
    if (StoryEvent_GetTrigger(SysWork_GetStoryEvent()) == TRIGGER_ACADEMY) {
        Ov000_SetAcademyBackground(variant, args[1], partOfDay);
    } else if (args[1] == -1) {
        switch (script->state.place) {
        case STORY_PLACE_ROOM:
            Ov012_ShowObjectPicture(1);
            break;
        case STORY_PLACE_MAP:
            Ov011_ShowPicture(1);
            break;
        }
    } else {
        Ov000_ChangeBackground(variant, args[1], partOfDay);
    }
    return 1;
}
