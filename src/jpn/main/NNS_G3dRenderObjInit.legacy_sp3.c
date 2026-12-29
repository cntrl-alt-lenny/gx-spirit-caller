#include <nitro/mi.h>

#include "../game/library_objects.h"

void NNS_G3dRenderObjInit(G3dRenderObj *object, G3dModel *model) {
    Fill32(0, object, sizeof(*object));
    object->matAnmFunc = gG3dDefaultBlendMatFunc;
    object->jntAnmFunc = gG3dAnmBlendJntFunc;
    object->visAnmFunc = gG3dDefaultBlendVisFunc;
    object->model = model;
}
