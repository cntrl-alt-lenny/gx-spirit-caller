/* gG3dShapeFuncs: the functions for the kinds of shapes (NNSi_G3dFuncSbc_SHP); only the first
 * kind has one. */
struct G3dRenderState;          /* game/library_objects.h */
struct G3dShape;
extern void G3d_SendDisplayList(struct G3dRenderState *state, int unused, struct G3dShape *shape);

void (*gG3dShapeFuncs[4])() = { G3d_SendDisplayList };
