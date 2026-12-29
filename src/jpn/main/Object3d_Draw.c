#include "../game/object_model.h"
#include "../game/object3d.h"

extern void MTX_Concat43(Matrix43 *left, Matrix43 *right, Matrix43 *out);

/* Draws the objects of both views. An object is left out while it or its parent waits for its
 * textures. */
void Object3d_Draw(void) {
    int viewIndex, i;
    Object3dView *view;
    Object3d *object;
    Matrix43 position, direction, temp, viewPosition, viewDirection;

    Object3d_GetView(0);
    Object3d_UpdateFade();
    gObject3dState.usedPolygonIds = 0;
    for (viewIndex = 0; viewIndex < VIEW_COUNT; viewIndex++) {
        view = Object3d_GetView(viewIndex);
        if (view->enabled) {
            if (view->update) {
                view->update(view);
            }
            REG_MTX_MODE = MTX_MODE_TEXTURE;
            REG_MTX_IDENTITY = 0;
            REG_MTX_MODE = MTX_MODE_POSITION_VECTOR;
            Object3d_CopyMatrix(&view->position, &viewPosition);
            Object3d_CopyMatrix(&view->direction, &viewDirection);
            for (i = 0; i < gObject3dState.count; i++) {
                object = &gObject3dState.objects[i];
                if (object->view == viewIndex && (!object->parent || !object->parent->uploading) &&
                    !object->uploading && object->used && object->ready) {
                    Object3d_CopyMatrix(&viewPosition, &position);
                    Object3d_CopyMatrix(&viewDirection, &direction);
                    if (object->x || object->y || object->z) {
                        Object3d_MakeTranslationMatrix(&temp, object->x, object->y, object->z);
                        Object3d_MultiplyMatrices(&position, &temp, &position);
                    }
                    if (object->billboard) {
                        MTX_Concat43(&gScriptCameraMatrix, &position, &position);
                    }
                    if (object->rotateXFirst) {
                        if (object->rotationX) {
                            Object3d_MakeRotationX(temp.m, object->rotationX);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (object->rotationY) {
                            Object3d_MakeRotationY(temp.m, object->rotationY);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (object->rotationZ) {
                            Object3d_MakeRotationZ(temp.m, object->rotationZ);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                    } else {
                        if (object->rotationZ) {
                            Object3d_MakeRotationZ(temp.m, object->rotationZ);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (object->rotationY) {
                            Object3d_MakeRotationY(temp.m, object->rotationY);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                        if (object->rotationX) {
                            Object3d_MakeRotationX(temp.m, object->rotationX);
                            Object3d_MultiplyMatrices(&position, &temp, &position);
                            Object3d_MultiplyMatrices(&direction, &temp, &direction);
                        }
                    }
                    if (object->scaleX != SCALE_ONE || object->scaleY != SCALE_ONE ||
                        object->scaleZ != SCALE_ONE) {
                        Object3d_MakeScaleMatrix(&temp, object->scaleX, object->scaleY,
                            object->scaleZ);
                        Object3d_MultiplyMatrices(&position, &temp, &position);
                    }
                    if (object->nodeAnimation) {
                        if (object->nodeAnimationOn) {
                            Object3d_TransformAnimatedNodes(object, 0, &position, &direction);
                        }
                    } else {
                        Object3d_TransformNodes(object, 0, &position, &direction);
                    }
                    object->draw(object, 0);
                }
            }
        }
    }
}
