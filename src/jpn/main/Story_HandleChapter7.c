/* Chapter 7. In its second part the story gives one of three spirits, by chance. */
#include "../game/scene.h"
#include "../game/system_calls.h"

extern void Spirit_Obtain(int duelist);

typedef struct {
    u8 spirits[3];
} SpiritChoices;
extern SpiritChoices gStoryChapter7Spirits;

void Story_HandleChapter7(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPartOfDay() != PART_OF_DAY_NIGHT) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_SLEEP) {
            return;
        }
        if ((int)Save_GetSchoolLevel() < 6) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(7, 1, 0);
        system->staysUp = 1;
        MapPlace_Open(MAP_DRIED_WELL);
        SysWork_SetMusic(19);
        return;
    case 2:
        if (SysWork_GetPlace() != PLACE_ON_MAP(MAP_DRIED_WELL)) {
            return;
        }
        if (system->keepStoryDay == 0) {
            SpiritChoices choices = gStoryChapter7Spirits;
            u32 spirit;
            u32 language;

            gRandom.seed = gRandom.multiplier * gRandom.seed
                + gRandom.increment;
            language = gSave.language;
            spirit = choices.spirits[(unsigned long long)(u32)(gRandom.seed >> 32) * 3 >> 32];
            CardData_Load(language);
            Spirit_Obtain(spirit);
            CardData_Free();
            system->firstSpirit = spirit;
        }
        event->chapterScript = CHAPTER_SCRIPT(7, 2, 0);
        SysWork_MarkStoryDay();
        system->staysUp = 0;
        SysWork_ClearMusic();
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) != STORY_TRIGGER_ROOM) {
            return;
        }
        event->chapterScript = CHAPTER_SCRIPT(7, 3, 0);
        SysWork_MarkStoryDay();
        if (system->keepStoryDay != 0) {
            return;
        }
        Mail_SendSpecial(3);
        return;
    }
}
