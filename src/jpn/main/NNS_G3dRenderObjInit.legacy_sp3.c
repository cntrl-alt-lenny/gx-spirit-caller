#include <nitro/mi.h>

#include "../game/library_objects.h"

void NNS_G3dRenderObjInit(G3dRenderObj *p, G3dModel *model) {
    Fill32(0, p, sizeof(*p));
    p->matAnmFunc = gG3dDefaultBlendMatFunc;
    p->jntAnmFunc = gG3dAnmBlendJntFunc;
    p->unk1c = gG3dDefaultBlendVisFunc;
    p->model = model;
}
