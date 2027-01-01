#include "game/model_commands.h"
#include <nnsys/g3d_ge.h>
#include "game/library_objects.h"

extern void MI_Zero36B(void *dst);
#include "game/g3d_pivot.h"

/* The node transform command: gets the node's transform (recorded, animated or from the model) and
 * sends it. mode is the option of the command: 0x40 and 0x60 restore a matrix first, 0x20 and 0x60
 * store one afterwards. With G3D_STATE_SKIP_TRANSFORM, 0x20 and 0x60 only restore the matrix of slot
 * pc[4], and 0x40 only steps over the command. */
void G3d_RunNodeTransformCommand(G3dRenderState *state, int mode) {
    int node = state->pc[1];
    int length = 4;
    int timing;
    int skip;
    G3dJointResult *result;
    short *data;
    unsigned short *nodeData;
    int pivot;
    int a, b;

    state->node = node;
    state->flags |= G3D_STATE_NODE_SET;
    if (state->flags & G3D_STATE_SKIP_TRANSFORM) {
        if (mode == 0x40 || mode == 0x60) {
            length++;
        }
        if (mode == 0x20 || mode == 0x60) {
            length++;
            if (!(state->flags & G3D_STATE_NO_GE_COMMANDS)) {
                int matrix = state->pc[4];

                NNS_G3dGeBufferOP_N(0x14, &matrix, 1);
            }
        }
        state->pc += length;
        return;
    }
    if (mode == 0x40 || mode == 0x60) {
        int matrix;

        length++;
        if (mode == 0x40) {
            matrix = state->pc[4];
        } else {
            matrix = state->pc[5];
        }
        if (!(state->flags & G3D_STATE_NO_GE_COMMANDS)) {
            NNS_G3dGeBufferOP_N(0x14, &matrix, 1);
        }
    }
    state->jointResult = &state->tmpJointResult;
    if (state->callback[G3D_SBC_NODE_TRANSFORM] != 0) {
        timing = state->callbackTiming[G3D_SBC_NODE_TRANSFORM];
    } else {
        timing = 0;
    }
    if (timing == 1) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_NODE_TRANSFORM](state);
        if (state->callback[G3D_SBC_NODE_TRANSFORM] != 0) {
            timing = state->callbackTiming[G3D_SBC_NODE_TRANSFORM];
        } else {
            timing = 0;
        }
        skip = state->flags & G3D_STATE_SKIP;
    } else {
        skip = 0;
    }
    if (skip == 0) {
        if (state->renderObj->recordedJoints != 0) {
            result = &state->renderObj->recordedJoints[node];
            skip = !(state->flags & G3D_STATE_RECORD);
        } else {
            result = &state->tmpJointResult;
            skip = 0;
        }
        if (skip == 0) {
            result->flags = 0;
            if (state->renderObj->jntAnm == 0 ||
                state->renderObj->jntAnmFunc(result, state->renderObj->jntAnm, node) == 0) {
                unsigned char *nodes = state->nodeDictionary;
                G3dDictEntries *entries =
                    (G3dDictEntries *)(nodes + ((G3dDictionary *)nodes)->entriesOffset);
                unsigned char *entry = entries->data + entries->entrySize * node;

                nodeData = (unsigned short *)(nodes + *(int *)entry);
                data = (short *)(nodeData + 2);
                if (*nodeData & 1) {
                    result->flags |= G3D_JOINT_TRANS_ZERO;
                } else {
                    result->translation[0] = ((int *)data)[0];
                    result->translation[1] = ((int *)data)[1];
                    result->translation[2] = ((int *)data)[2];
                    data += 6;
                }
                if (*nodeData & 2) {
                    result->flags |= G3D_JOINT_ROT_ZERO;
                } else if (*nodeData & 8) {
                    pivot = (*nodeData & 0xf0) >> 4;
                    a = data[0];
                    b = data[1];
                    MI_Zero36B(result->rotation);
                    result->rotation[pivot] = (*nodeData & 0x100) ? -0x1000 : 0x1000;
                    data += 2;
                    result->rotation[gG3dPivotCells[pivot].firstA] = a;
                    result->rotation[gG3dPivotCells[pivot].firstB] = b;
                    if (*nodeData & 0x200) {
                        b = -b;
                    }
                    result->rotation[gG3dPivotCells[pivot].secondB] = b;
                    if (*nodeData & 0x400) {
                        a = -a;
                    }
                    result->rotation[gG3dPivotCells[pivot].secondA] = a;
                } else {
                    result->rotation[0] = ((short *)nodeData)[1];
                    result->rotation[1] = data[0];
                    result->rotation[2] = data[1];
                    result->rotation[3] = data[2];
                    result->rotation[4] = data[3];
                    result->rotation[5] = data[4];
                    result->rotation[6] = data[5];
                    result->rotation[7] = data[6];
                    result->rotation[8] = data[7];
                    data += 8;
                }
                state->jointScaleFunc(result, data, state->pc, *nodeData);
            }
        }
        state->jointResult = result;
    }
    if (timing == 2) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_NODE_TRANSFORM](state);
        if (state->callback[G3D_SBC_NODE_TRANSFORM] != 0) {
            timing = state->callbackTiming[G3D_SBC_NODE_TRANSFORM];
        } else {
            timing = 0;
        }
        skip = state->flags & G3D_STATE_SKIP;
    } else {
        skip = 0;
    }
    if (skip == 0) {
        if (!(state->flags & G3D_STATE_NO_GE_COMMANDS)) {
            state->sendJointSrtFunc(state->jointResult);
        }
    }
    state->jointResult = 0;
    if (timing == 3) {
        state->flags &= ~G3D_STATE_SKIP;
        state->callback[G3D_SBC_NODE_TRANSFORM](state);
        skip = state->flags & G3D_STATE_SKIP;
    } else {
        skip = 0;
    }
    if (mode == 0x20 || mode == 0x60) {
        length++;
        if (skip == 0 && !(state->flags & G3D_STATE_NO_GE_COMMANDS)) {
            int matrix = state->pc[4];

            NNS_G3dGeBufferOP_N(0x13, &matrix, 1);
        }
    }
    state->pc += length;
}
