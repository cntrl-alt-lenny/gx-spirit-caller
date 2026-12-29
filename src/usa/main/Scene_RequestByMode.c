#include "../game/scene.h"

/* The callback of a scene mode, asking for its overlays first; 0 for a mode without one. */
SceneStep Scene_RequestByMode(int mode) {
    int index = gSceneModeTargets[mode].index;
    SceneEntry *entry;

    if (index == -1) {
        return 0;
    }
    if (index & 0xff000000) {
        return gSceneModeTargets[mode].callback;
    }
    entry = &gSceneTable[index];
    if (entry->overlay >= 0) {
        Overlay_Request(entry->overlay, entry->secondOverlay, 0);
    }
    return gSceneTable[gSceneModeTargets[mode].index].callback;
}
