#include "../game/object_model.h"
#include "../game/object3d.h"

/* Prepares and enables one of the two views, and returns it. */
Object3dView *Object3d_InitView(int kind, int index) {
    Object3dView *view;

    if (index < 0 || index >= VIEW_COUNT) {
        return 0;
    }

    view = &gObject3dViews[index];
    view->enabled = 1;
    Object3d_SetIdentityMatrix(view->position.m);
    Object3d_SetIdentityMatrix(view->direction.m);

    view->eyeX = 0;
    view->eyeY = 0;
    view->eyeZ = 0xa000;
    view->targetX = 0;
    view->targetY = 0;
    view->targetZ = 0;
    view->upX = 0;
    view->upY = 0x1000;
    view->upZ = 0;
    view->unk90 = 0;

    switch (kind) {
    case VIEW_CAMERA:
        view->unk9c = 0x7500;
        view->unk94 = 0;
        view->unk96 = 0;
        view->unk98 = 0;
        view->unk9a = 0x8000;
        view->unk84 = 0;
        view->unk88 = 0;
        view->unk8c = 0;
        view->eyeX = 0;
        view->eyeY = 0;
        view->eyeZ = 0x8fb2;
        view->targetX = 0;
        view->targetY = 0;
        view->targetZ = 0;
        view->unkA0 = 25.0f;
        view->kind = VIEW_CAMERA;
        view->prepare = 0;
        view->update = 0;
        break;
    case VIEW_FLAT:
        view->kind = VIEW_FLAT;
        view->prepare = 0;
        view->update = Object3d_SetOrthographicView;
        break;
    default:
        break;
    }

    return view;
}
