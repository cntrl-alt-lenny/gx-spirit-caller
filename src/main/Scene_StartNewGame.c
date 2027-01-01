#include "game/scene.h"

/* The game starts on the map, as if the player had just left the room. */
void Scene_StartNewGame(void) {
    gSharedState.mode = SCENE_MODE_ROOM;
    gSharedState.result = 1;
    Scene_Push();
    gSharedState.mode = SCENE_MODE_MAP - 1;
}
