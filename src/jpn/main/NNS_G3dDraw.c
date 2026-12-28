#include <nitro/mi.h>
#include "../game/library_objects.h"

extern G3dRenderState *gG3dRenderState;
extern void updateHintVec_(unsigned int *hints, G3dAnmObj *anm);
extern void G3dDrawInternal_(G3dRenderState *state, G3dRenderObj *obj);

/* Draws a model. The render state is the one gG3dRenderState points to, else one on the stack. */
void NNS_G3dDraw(G3dRenderObj *obj) {
    G3dRenderState state;

    if ((obj->flags & G3D_OBJ_HINTS_OLD) == G3D_OBJ_HINTS_OLD) {
        Fill32(0, obj->matHints, sizeof(obj->matHints));
        Fill32(0, obj->jntHints, sizeof(obj->jntHints));
        Fill32(0, obj->visHints, sizeof(obj->visHints));
        if (obj->matAnm != 0) {
            updateHintVec_(obj->matHints, obj->matAnm);
        }
        if (obj->jntAnm != 0) {
            updateHintVec_(obj->jntHints, obj->jntAnm);
        }
        if (obj->visAnm != 0) {
            updateHintVec_(obj->visHints, obj->visAnm);
        }
        obj->flags &= ~G3D_OBJ_HINTS_OLD;
    }
    if (gG3dRenderState != 0) {
        G3dDrawInternal_(gG3dRenderState, obj);
        return;
    }
    gG3dRenderState = &state;
    G3dDrawInternal_(&state, obj);
    gG3dRenderState = 0;
}
