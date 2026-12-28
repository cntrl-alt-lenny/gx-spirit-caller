#include "../game/object3d.h"
#include <nitro/g3.h>

/* The matrix of this node. With an index in place of the byte offset the code does not match. */
#define OWN(matrices) ((Matrix43 *)((char *)(matrices) + matrixOffset))

/* Works out the matrices of a node, its children and its siblings, and stores them where the display
 * lists look for them: on the matrix stack, or in Model.matrices. The direction matrix turns with
 * the node but does not move or scale. */
void Object3d_TransformNodes(Object3d *object, int nodeIndex, Matrix43 *position,
    Matrix43 *direction) {
    char *directions;               /* Matrix43 too, but only this type matches */
    Matrix43 *positions;
    ModelNode *node;
    int matrixOffset, i;
    Matrix43 *siblingDirections;

    if (!object) {
        return;
    }
    /* &nodes[nodeIndex], by way of i: the plain form does not match, here and below. */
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
    if (node->x || node->y || node->z) {
        Object3d_MakeTranslationMatrix(&gObject3dScratchMatrix, node->x, node->y, node->z);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
    }
    if (node->rotationZ) {
        Object3d_MakeRotationZ(gObject3dScratchMatrix.m, node->rotationZ);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
        Object3d_MultiplyMatrices(OWN(directions), &gObject3dScratchMatrix, OWN(directions));
    }
    if (node->rotationY) {
        Object3d_MakeRotationY(gObject3dScratchMatrix.m, node->rotationY);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
        Object3d_MultiplyMatrices(OWN(directions), &gObject3dScratchMatrix, OWN(directions));
    }
    if (node->rotationX) {
        Object3d_MakeRotationX(gObject3dScratchMatrix.m, node->rotationX);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
        Object3d_MultiplyMatrices(OWN(directions), &gObject3dScratchMatrix, OWN(directions));
    }
    if (node->scaleX != SCALE_ONE || node->scaleY != SCALE_ONE || node->scaleZ != SCALE_ONE) {
        Object3d_MakeScaleMatrix(&gObject3dScratchMatrix, node->scaleX, node->scaleY, node->scaleZ);
        Object3d_MultiplyMatrices(OWN(positions), &gObject3dScratchMatrix, OWN(positions));
    }
    i = nodeIndex * sizeof(ModelNode);
    node = (ModelNode *)((char *)object->model.nodes + i);
    if (!node) {
        return;
    }
    if (node->child != NO_NODE) {
        Object3d_TransformNodes(object, node->child, OWN(positions), OWN(directions));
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
        Object3d_TransformNodes(object, node->sibling, OWN(gObject3dSavedPositionMatrices),
            OWN(siblingDirections));
    }
}
