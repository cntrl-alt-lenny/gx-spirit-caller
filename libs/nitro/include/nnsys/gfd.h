/* nnsys/gfd.h: NitroSystem: texture memory for one frame.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NNSYS_GFD_H_
#define NNSYS_GFD_H_

#ifdef __cplusplus
extern "C" {
#endif

/* useAsDefault: the general allocation functions then use this manager. */
void NNS_GfdInitFrmTexVramManager(unsigned int slots, int useAsDefault);
void NNS_GfdInitFrmPlttVramManager(int size, int useAsDefault);

#ifdef __cplusplus
}
#endif

#endif
