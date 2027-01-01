#include "game/gx_dma.h"
#include "game/object_tracks.h"
#include "game/object_model.h"
#include "game/display_tables.h"

#include <nitro/g3.h>

#include "game/object3d.h"

#include "game/texture_matrices.h"

extern void MI_SendGXCommand(u32 dmaNo, void *src, u32 size);

/* Draws the display lists of a node, then its child and its sibling. drawIndices holds pairs:
 * material, display list. Models with more matrices than the hardware stack load them by hand
 * at each restore command (0x14). */
void Object3d_DrawNode(Object3d *object, int nodeIndex) {
    ModelNode *node;
    int visible;
    int pair, next, i;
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
        FrameState *state = &((FrameState *)object->visibilityStates)[nodeIndex];

        if (track->active) {
            visible = track->visible[state->pos.index];
        }
    }
    if (node->drawCount > 0 && visible) {
        pair = node->firstDraw;
        i = 0;
        next = pair + 1;
        for (; i < node->drawCount; i++, pair += 2, next += 2) {
            if (Object3d_ApplyMaterial(object, object->model.drawIndices[pair])) {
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

                        /* 0x30: diffuse and ambient; the ambient half is replaced. */
                        if (cmd == 0x30) {
                            words[j + 1] = (unsigned short)words[j + 1] | (colour << 16);
                        }
                        j += n + 1;
                    }
                }
                if (object->textureMatrices &&
                    object->textureMatrices[object->model.drawIndices[pair]]) {
                    G3d_LoadTextureMatrix(
                        object->textureMatrices[object->model.drawIndices[pair]]);
                    REG_MTX_MODE = MTX_MODE_POSITION_VECTOR;
                }
                if (!object->model.matrices) {
                    MI_SendGXCommand(gGxDmaChannel,
                        object->model.displayLists[listIndex].commands,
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
                REG_COLOR = 0x7fff;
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
