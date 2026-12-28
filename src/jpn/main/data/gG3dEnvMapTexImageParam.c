#include "../../game/geometry_commands.h"
#include "../../game/model_callbacks.h"

/* gG3dMaterialFuncs: the functions for the kinds of materials (NNSi_G3dFuncSbc_MAT); only the first
 * kind has one. The variable before it begins at zero but lies in .data. */
#pragma explicit_zero_data on
unsigned int gG3dEnvMapTexImageParam[1] = { 0 };

struct G3dRenderState;          /* game/library_objects.h */
struct G3dMaterial;
extern void G3d_ApplyMaterial(struct G3dRenderState *state, int mode, struct G3dMaterial *material,
    unsigned int materialIndex);

MaterialHandler gG3dMaterialFuncs[4] = { G3d_ApplyMaterial };
