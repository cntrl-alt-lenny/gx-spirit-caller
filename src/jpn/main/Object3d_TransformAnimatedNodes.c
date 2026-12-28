#include "../game/object3d.h"
#include <nitro/g3.h>

/* The matrix of this node. With an index in place of the byte offset the code does not match. */
#define OWN(matrices) ((Matrix43 *)((char *)(matrices) + matrixOffset))

/* gObject3dSampledTransform.x, but the original counts from the start of gObject3dState. */
#define SAMPLE_BASE 0x78
#define SAMPLE_X (*(int *)((char *)&gObject3dState + SAMPLE_BASE + (u32)&((ModelNode *)0)->x))

/* As Object3d_TransformNodes, with the transforms of the current frame of Object3d.nodeAnimation in
 * place of those of the model. */
void Object3d_TransformAnimatedNodes(Object3d *object, int nodeIndex, Matrix43 *position,
    Matrix43 *direction) {
    char *directions;               /* Matrix43 too, but only this type matches */
    Matrix43 *positions;
    ModelNode *node;
    int matrixOffset, i;
    Matrix43 *siblingDirections;
    ModelNode *sample;

    if (!object) {
        return;
    }
    /* &nodes[nodeIndex], by way of i as in Object3d_TransformNodes. */
    i = nodeIndex * sizeof(ModelNode);
    node = (ModelNode *)((char *)object->model.nodes + i);
    if (!node) {
        return;
    }
    matrixOffset = nodeIndex * sizeof(Matrix43);
    positions = gObject3dNodeMatrices;
    directions = (char *)gObject3dNodeVectorMatrices;
    Object3d_CopyMatrix(position, OWN(positions));
    Object3d_CopyMatrix(direction, OWN(directions));
    Object3d_CopyMatrix(position, OWN(gObject3dSavedPositionMatrices));
    siblingDirections = gObject3d_IncomingNodeMatrices;
    Object3d_CopyMatrix(direction, OWN(siblingDirections));
    sample = &gObject3dSampledTransform;
    Object3d_SampleNodeTransform(object, nodeIndex, object->nodeFrame, sample);
    if (SAMPLE_X || sample->y || sample->z) {
        Object3d_MakeTranslationMatrix(&gObject3dScratchMatrix, sample->x, sample->y, sample->z);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
    }
    if (sample->rotationZ) {
        Object3d_MakeRotationZ(gObject3dScratchMatrix.m, sample->rotationZ);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
        Object3d_MultiplyMatrices(OWN(directions), &gObject3dScratchMatrix, OWN(directions));
    }
    if (sample->rotationY) {
        Object3d_MakeRotationY(gObject3dScratchMatrix.m, sample->rotationY);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
        Object3d_MultiplyMatrices(OWN(directions), &gObject3dScratchMatrix, OWN(directions));
    }
    if (sample->rotationX) {
        Object3d_MakeRotationX(gObject3dScratchMatrix.m, sample->rotationX);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
        Object3d_MultiplyMatrices(OWN(directions), &gObject3dScratchMatrix, OWN(directions));
    }
    if (sample->scaleX != SCALE_ONE || sample->scaleY != SCALE_ONE ||
        sample->scaleZ != SCALE_ONE) {
        Object3d_MakeScaleMatrix(&gObject3dScratchMatrix, sample->scaleX, sample->scaleY, sample->scaleZ);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
    }
    i = nodeIndex * sizeof(ModelNode);
    node = (ModelNode *)((char *)object->model.nodes + i);
    if (!node) {
        return;
    }
    if (node->child != NO_NODE) {
        Object3d_TransformAnimatedNodes(object, node->child, OWN(positions), OWN(directions));
    }
    if (!object->model.matrices) {
        for (i = 0; i < object->model.matrixCount; i++) {
            if (nodeIndex == object->model.matrixNodes[i]) {
                REG_MTX_MODE = MTX_MODE_POSITION_VECTOR;
                G3_LoadMtx43(OWN(directions));
                REG_MTX_STORE = i;
                REG_MTX_MODE = MTX_MODE_POSITION;
                Object3d_ShiftMatrixBasis(OWN(positions)->m, object->model.scaleShift);
                G3_LoadMtx43(OWN(positions));
                REG_MTX_STORE = i;
                break;
            }
        }
    } else {
        for (i = 0; i < object->model.matrixCount; i++) {
            if (nodeIndex == object->model.matrixNodes[i]) {
                Object3d_ShiftMatrixBasis(OWN(positions)->m, object->model.scaleShift);
                i *= 2;
                Object3d_CopyMatrix(OWN(positions), &object->model.matrices[i]);
                Object3d_CopyMatrix(OWN(directions), &object->model.matrices[i + 1]);
                break;
            }
        }
    }
    if (node->sibling != NO_NODE) {
        Object3d_TransformAnimatedNodes(object, node->sibling, OWN(gObject3dSavedPositionMatrices),
            OWN(siblingDirections));
    }
}
