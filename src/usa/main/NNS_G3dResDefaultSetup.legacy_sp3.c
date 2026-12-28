#include "../game/library_objects.h"

/* The signatures of the other resource files; BTX0 is in the header. */
#define G3D_SIGNATURE_BMD0 0x30444d42 /* models */
#define G3D_SIGNATURE_BCA0 0x30414342
#define G3D_SIGNATURE_BMA0 0x30414d42
#define G3D_SIGNATURE_BTA0 0x30415442
#define G3D_SIGNATURE_BVA0 0x30415642
#define G3D_SIGNATURE_BTP0 0x30505442

extern void *NNS_G3dGetTex(G3dResFile *file);
extern void *NNS_G3dGetMdlSet(G3dResFile *file);
extern int NNS_G3dTexGetRequiredSize(const unsigned short *tex);
extern int NNS_G3dTex4x4GetRequiredSize(const unsigned short *tex);
struct ModelSet;
extern int NNS_G3dPlttGetRequiredSize(G3dTex *tex);
extern void NNS_G3dTexSetTexKey(G3dTex *tex, int texKey, int tex4x4Key);
extern void NNS_G3dPlttSetPlttKey(void *tex, int key);
extern void NNS_G3dTexLoad(G3dTex *tex, int beginAndEnd);
extern void NNS_G3dPlttLoad(G3dTex *tex, int beginAndEnd);
extern int NNS_G3dBindMdlSet(struct ModelSet *modelSet, G3dTex *tex);
extern unsigned int (*gNNS_GfdTexVramAllocFunc)(unsigned int size, unsigned int mode, int unused);
extern int (*gGfdFreeTexVramFunc)(unsigned int key);
extern unsigned int (*gGfdPlttVramAlloc)(unsigned int size, int flag, int direction);
extern int (*gGfdFreePlttVram)(unsigned int key);

/* Sets up a loaded resource file: gives its textures and palettes VRAM, loads them and binds the
 * models to them. Returns 0 if there is no VRAM left or the file is of an unknown kind. */
int NNS_G3dResDefaultSetup(void *file) {
    G3dTex *tex;
    int texKey, tex4x4Key, plttKey; /* each holds the size needed first */
    int texOk, tex4x4Ok, plttOk;

    switch (*(unsigned int *)file) {
    case G3D_SIGNATURE_BMD0:
    case G3D_SIGNATURE_BTX0:
        texOk = 1;
        tex4x4Ok = 1;
        plttOk = 1;
        tex = NNS_G3dGetTex((G3dResFile *)file);
        if (tex != 0) {
            texKey = NNS_G3dTexGetRequiredSize((const unsigned short *)tex);
            tex4x4Key = NNS_G3dTex4x4GetRequiredSize((const unsigned short *)tex);
            plttKey = NNS_G3dPlttGetRequiredSize(tex);
            if (texKey != 0) {
                texKey = gNNS_GfdTexVramAllocFunc(texKey, 0, 0);
                if (texKey == 0) {
                    texOk = 0;
                }
            } else {
                texKey = 0;
            }
            if (tex4x4Key != 0) {
                tex4x4Key = gNNS_GfdTexVramAllocFunc(tex4x4Key, 1, 0);
                if (tex4x4Key == 0) {
                    tex4x4Ok = 0;
                }
            } else {
                tex4x4Key = 0;
            }
            if (plttKey != 0) {
                plttKey = gGfdPlttVramAlloc(plttKey, tex->tex4x4Flags & 0x8000, 0);
                if (plttKey == 0) {
                    plttOk = 0;
                }
            } else {
                plttKey = 0;
            }
            if (!texOk || !tex4x4Ok || !plttOk) {
                gGfdFreePlttVram(plttKey);
                gGfdFreeTexVramFunc(tex4x4Key);
                gGfdFreeTexVramFunc(texKey);
                return 0;
            }
            NNS_G3dTexSetTexKey(tex, texKey, tex4x4Key);
            NNS_G3dPlttSetPlttKey(tex, plttKey);
            NNS_G3dTexLoad(tex, 1);
            NNS_G3dPlttLoad(tex, 1);
        }
        if (*(unsigned int *)file == G3D_SIGNATURE_BMD0) {
            struct ModelSet *modelSet = NNS_G3dGetMdlSet((G3dResFile *)file);

            if (tex != 0) {
                NNS_G3dBindMdlSet(modelSet, tex);
            }
        }
        return 1;
    case G3D_SIGNATURE_BCA0:
    case G3D_SIGNATURE_BMA0:
    case G3D_SIGNATURE_BTA0:
    case G3D_SIGNATURE_BVA0:
    case G3D_SIGNATURE_BTP0:
        return 1;
    default:
        return 0;
    }
}
