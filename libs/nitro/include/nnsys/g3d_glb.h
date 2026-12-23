/* nnsys/g3d_glb.h: NitroSystem: the global 3D state.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_G3D_GLB_H_
#define NNSYS_G3D_GLB_H_

#ifdef __cplusplus
extern "C" {
#endif

void NNS_G3dGlbInit(void);
void NNS_G3dGlbFlushP(void);

#ifdef __cplusplus
}
#endif

#endif
