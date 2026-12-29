#ifndef GAME_MODEL_RESOURCES_H_
#define GAME_MODEL_RESOURCES_H_

#include "../game/model_lookup.h"
#include "../game/library_objects.h"

/* Bind model resources and load textures and palettes. */

extern void G3d_InstallCommandBuffer(int *p);
extern void G3d_ResetMatrixStacks(void);
extern int NNS_G3dBindMdlPltt(G3dModel *model, G3dTex *tex);
extern int NNS_G3dBindMdlTex(G3dModel *model, G3dTex *tex);
extern void NNS_G3dGeSendDL(unsigned char *ptr, unsigned int count);
extern void NNS_G3dGeWaitSendDL(void);
extern void NNS_G3dGetCurrentMtx(void *position, void *vector);
extern void *NNS_G3dGetResDataByName(const G3dDictionary *dict, const G3dResName *name);
extern void *NNS_G3dGetTex(G3dResFile *file);
extern void NNS_G3dInit(void);
extern void NNS_G3dMdlSetMdlCullMode(G3dModel *model, int material, int cull);
extern void NNS_G3dMdlSetMdlLightEnableFlag(G3dModel *model, int material, int lights);
extern int NNS_G3dPlttGetRequiredSize(G3dTex *tex);
extern void NNS_G3dPlttLoad(G3dTex *tex, int beginAndEnd);
extern void NNS_G3dPlttSetPlttKey(void *tex, int key);
extern int NNS_G3dResDefaultSetup(void *file);
extern int NNS_G3dTex4x4GetRequiredSize(const unsigned short *p);
extern int NNS_G3dTexGetRequiredSize(const unsigned short *p);
extern void NNS_G3dTexLoad(G3dTex *tex, int beginAndEnd);
extern void NNS_G3dTexSetTexKey(G3dTex *tex, int texKey, int tex4x4Key);
extern void bindMdlPltt_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dPlttDictData *data);
extern void bindMdlTex_Internal_(G3dMaterialSet *materials, G3dBindList *list, G3dTex *tex,
    G3dTexDictData *data);

/* The model block of a resource file. */
typedef struct ModelSet {
    unsigned int signature;
    unsigned int size;
    G3dDictionary models; /* 0x08: the data of an entry is the offset of a model */
} ModelSet;

extern int NNS_G3dBindMdlSet(struct ModelSet *modelSet, G3dTex *tex);

#endif /* GAME_MODEL_RESOURCES_H_ */
