#include "../game/system_work.h"

/* Called when the map and the room start: forgets the next scene and the place. A script that starts
 * after it can ask for a scene again. */
void StoryEvent_ClearNextSceneAndPlace(void) {
    SavedSystem *system = SAVED_SYSTEM();

    system->event.nextScene = 0;
    system->place = 0;
    system->unk900_19 = 0;
    system->unk900_21 = 0;
}
