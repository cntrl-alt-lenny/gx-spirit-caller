/* SetDuelType(duelist, kind, place, part of the day): the scene that follows is this duel. -1
 * stands for the part of the day that it is now. */
#include "../game/ov000_story.h"

int Ov000_CmdSetDuelType(int *args) {
    int partOfDay;

    SysWork_GetStoryEvent()->duelist = args[0];
    SysWork_GetStoryEvent()->duelKind = args[1];
    partOfDay = args[3];
    if (partOfDay == -1) {
        partOfDay = SysWork_GetPartOfDay();
    }
    SysWork_GetStoryEvent()->duelPlace = gOv000_DuelPlaces[args[2] - 1][partOfDay];
    SysWork_SetNextScene(1);
    SYSTEM_WORK()->storyChosen = 1;
    return 1;
}
