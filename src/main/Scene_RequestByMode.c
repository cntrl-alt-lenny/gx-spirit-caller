#include "game/scene.h"

/* A table entry can be a callback address, an overlay index or -1. */
typedef struct {
    SceneStep callback;
    int first, second, unk0c;
} SceneOverlay;

extern volatile int data_020c3bc0[];
extern SceneOverlay data_020c4204[];
extern void Overlay_Request(int first, int second, SceneStep start);

SceneStep Scene_RequestByMode(int mode) {
    int index = data_020c3bc0[mode];
    SceneOverlay *entry;

    if (index == -1) {
        return 0;
    }
    if (index & 0xff000000) {
        return (SceneStep)data_020c3bc0[mode];
    }
    entry = &data_020c4204[index];
    if (entry->first >= 0) {
        Overlay_Request(entry->first, entry->second, 0);
    }
    return data_020c4204[data_020c3bc0[mode]].callback;
}
