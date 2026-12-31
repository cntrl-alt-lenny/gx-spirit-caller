/* A duelist met in a place is marked as talked to after the script is chosen. The European version
 * does it before. */
#include "../game/ov011_core.h"

extern void Ov011_SetDuel(int opponent, int kind, int field);
extern int Ov011_StartStoryAndGetSpotField(void);

/* The player has arrived at what the radar had found. In a place: runs the script of the duelist
 * who is there or of the story, starts the scene of the place, or says that nobody is here.
 * Outside: the script of the duelist or the event. */
void Ov011_MeetPerson(void) {
    MapWork *map = &gOv011_Map;
    int place, duelist, number;

    StoryEvent_SetTrigger(STORY_TRIGGER_MEETING);
    Ov011_UpdateAmbience(VIEW_ISLAND);
    gOv011_MapScene.work.enterPlace = 0;
    if (Ov011_GetSlotKind(gOv011_MapScene.work.targetSlot) == SLOT_PLACE) {
        place = Ov011_GetSlotPlace(map->targetSlot);
        number = place + PLACE_NUMBER;
        duelist = Ov011_FindDuelistToTalkToInPlace(place);
        SysWork_SetPlace(number);
        SCRIPT_WORK()->place = number;
        number = Ov011_GetPlaceField(number, SysWork_GetTime());
        if (duelist) {
            SysWork_SetDuelist(duelist);
            Ov011_StartStoryAndGetSpotField();
            Ov011_SetDuelistTalkedHere(duelist, 1);
        } else {
            SysWork_SetDuelist(0);
            StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
            if (Story_GetEventState() || StoryEvent_HasPendingEvent()) {
                Ov011_StartStoryAndGetSpotField();
            } else if (Ov011_IsPlaceWithScene(map->targetSlot)) {
                Ov011_LeaveMap();
                map->scriptStep = SCRIPT_STEP_HIDE;
                map->enterPlace = 1;
            } else {
                Ov000_RunScriptFile(gOv011_PathNoPerson);
                SYSTEM_WORK()->showWindow = 1;
            }
        }
    } else {
        duelist = Ov011_GetPersonDuelist(map->targetSlot);
        if (duelist == DUELIST_EVENT && SysWork_IsVisitEventSeen() == 0) {
            SysWork_SetPlace(NUMBER_EVENT);
            SysWork_SetDuelist(Ov011_GetPersonEvent(map->targetSlot));
            SysWork_SetVisitEventSeen(1);
        } else if (duelist != DUELIST_EVENT) {
            if (Duelist_GetState(duelist)->talkedHere == 0) {
                if (map->spot == 0) {
                    u32 colour = Ov011_GetHitMapColour(map->playerX >> 12, map->playerY >> 12);
                    u32 *bits = (u32 *)&map->view + 1;      /* the word that has map->spot */

                    /* This is map->spot = colour. The plain assignment gives other registers. */
                    *bits = ((colour << 28) >> 15) | (*bits & ~0x1e000);
                }
                SysWork_SetDuelist(duelist);
                Ov011_SetDuelistTalkedHere(duelist, 1);
            } else {
                StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
            }
        } else {
            StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
        }
        number = Ov011_StartStoryAndGetSpotField();
    }
    /* number is the field now. */
    if ((SCRIPT_WORK()->flags & SCRIPT_FLAG_100) || (SCRIPT_WORK()->flags & SCRIPT_FLAG_200)) {
        Ov011_SetDuel(duelist, 0, number);
    } else {
        SCRIPT_WORK()->place = 0;
    }
}
