#include "../game/display_tables.h"

#include <nitro/g3.h>

#include "../game/object3d.h"

struct M {
    int v[16];
};
typedef struct {
    int pad;
    signed int frame : 10;
    signed int rest : 22;
} VisibilityState;

extern int Object3d_ApplyMaterial(Object3d *object, int materialIndex);
extern void G3d_LoadTextureMatrix(struct M * m);
extern void MI_SendGXCommand(u32 dmaNo, void *src, u32 size);
extern int gGxDmaChannel;

void Object3d_DrawNode(Object3d *object, int nodeIndex) {
    ModelNode *node;
    int visible;
    int pos, next, i;
    int listIndex;

    if (!object) {
        return;
    }
    node = &object->model.nodes[nodeIndex];
    if (!node) {
        return;
    }
    visible = node->visible;
    if (object->useNodeMask) {
        visible = 1;
        if (!(object->nodeMask & (1 << nodeIndex))) {
            visible = 0;
        }
    }
    if (object->visibilityTracks) {
        VisibilityTrack *track = object->visibilityTracks->tracks[nodeIndex];
        VisibilityState *state = &((VisibilityState *)object->visibilityStates)[nodeIndex];

        if (track->active) {
            visible = track->visible[state->frame];
        }
    }
    if (node->drawCount > 0 && visible) {
        pos = node->firstDraw;
        i = 0;
        next = pos + 1;
        for (; i < node->drawCount; i++, pos += 2, next += 2) {
            if (Object3d_ApplyMaterial(object, object->model.drawIndices[pos])) {
                listIndex = object->model.drawIndices[next];
                if (object->useAmbientInLists) {
                    u32 *words;
                    int j;
                    int count = object->model.displayLists[listIndex].size >> 2;
                    unsigned short colour = gObject3dState.ambientColour;

                    words = object->model.displayLists[listIndex].commands;
                    j = 0;
                    for (; j < count;) {
                        int cmd = words[j];
                        int n = gObject3dCommandParamCounts[cmd];

                        if (cmd == 0x30) {
                            words[j + 1] = (unsigned short)words[j + 1] | (colour << 16);
                        }
                        j += n + 1;
                    }
                }
                if (object->textureMatrices && object->textureMatrices[object->model.drawIndices[pos]]) {
                    G3d_LoadTextureMatrix((struct M *)object->textureMatrices[object->model.drawIndices[pos]]);
                    REG_MTX_MODE = MTX_MODE_POSITION_VECTOR;
                }
                if (!object->model.matrices) {
                    MI_SendGXCommand(gGxDmaChannel, object->model.displayLists[listIndex].commands,
                        object->model.displayLists[listIndex].size);
                } else {
                    u32 *words;
                    int k;
                    int count = object->model.displayLists[listIndex].size >> 2;
                    int j = 0;

                    words = object->model.displayLists[listIndex].commands;
                    for (; j < count;) {
                        int cmd = words[j];

                        if (cmd == 0x14) {
                            k = words[j + 1];
                            REG_MTX_MODE = MTX_MODE_POSITION_VECTOR;
                            G3_LoadMtx43((char *)object->model.matrices +
                                (k * 2 + 1) * sizeof(Matrix43));
                            REG_MTX_MODE = MTX_MODE_POSITION;
                            G3_LoadMtx43((char *)object->model.matrices +
                                k * (2 * sizeof(Matrix43)));
                            j += gObject3dCommandParamCounts[cmd] + 1;
                        } else {
                            k = j;
                            for (; k < count;) {
                                int c = words[k];
                                int n = gObject3dCommandParamCounts[c];

                                if (c == 0x14) {
                                    break;
                                }
                                k += n + 1;
                            }
                            MI_SendGXCommand(gGxDmaChannel, &words[j], (k - j) * 4);
                            j = k;
                        }
                    }
                }
                *(volatile u32 *)0x04000480 = 0x7fff;
            }
        }
    }
    if (node->child != NO_NODE) {
        object->draw(object, node->child);
    }
    if (node->sibling != NO_NODE) {
        object->draw(object, node->sibling);
    }
}
