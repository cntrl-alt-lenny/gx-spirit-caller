#include "../game/story_tables.h"

#include "../game/scene.h"

/* An entry of the scene table. overlay and secondOverlay are indices for Overlay_Request. */
typedef struct {
    SceneStep callback;
    int overlay, secondOverlay;     /* overlay -1: nothing to load */
    const char *label;              /* the name of the scene, in Shift_JIS */
} SceneEntry;

extern SceneEntry gSceneTable[];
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
