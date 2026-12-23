/* nnsys/g3d_ge.h: NitroSystem: the buffer for geometry commands.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_G3D_GE_H_
#define NNSYS_G3D_GE_H_

#ifdef __cplusplus
extern "C" {
#endif

void NNS_G3dGeBufferOP_N(int command, const void *args, int count);
void NNS_G3dGeFlushBuffer(void);

#ifdef __cplusplus
}
#endif

#endif
