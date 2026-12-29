#include "../game/story_tables.h"

#include "../game/scene.h"

extern void Overlay_Request(int first, int second, SceneStep start);

/* The callback of a scene mode, asking for its overlays first; 0 for a mode without one. */
SceneStep Scene_RequestByMode(int mode) {
    int index = gSceneModeTargets[mode];
    SceneEntry *entry;

    if (index == -1) {
        return 0;
    }
    if (index & 0xff000000) {
        return (SceneStep)gSceneModeTargets[mode];
    }
    entry = &gSceneTable[index];
    if (entry->overlay >= 0) {
        Overlay_Request(entry->overlay, entry->secondOverlay, 0);
    }
    return gSceneTable[gSceneModeTargets[mode]].callback;
}
