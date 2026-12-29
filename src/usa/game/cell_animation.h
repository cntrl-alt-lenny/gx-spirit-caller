#ifndef GAME_CELL_ANIMATION_H_
#define GAME_CELL_ANIMATION_H_

#include "game/g2d_binary_file.h"
#include "../game/library_objects.h"
#include "../game/scene2d.h"
#include "game/sprite_palette.h"

/* Load sprite resources, step cell animations and control sprite transforms. */

extern void ApplyCurrentAnimResult_(CellAnimation *anim);
extern CellAnimation *CellAnimation_Alloc(int count);
extern u16 CellAnimation_GetFrameCount(CellAnimation *sprite);
extern int CellAnimation_IsPlaying(CellAnimation *sprite);
extern void G2d_ApplyCellFrame(CellAnimation *sprite, int frame);
extern void G2d_ResolvePictureData(void *picture);
extern int G2d_UnpackPictureBlock(G2dBinaryFile *container, void **out);
extern int GetPtrOamArrayHead_(G2dCellBank *bank);
extern int NNS_G2dBindAnimCtrl(void *animation, const void *sequence);
extern G2dAnimElement *NNS_G2dGetAnimCtrlCurrentElement(AnimationControl *control);
extern unsigned int NNS_G2dGetAnimCtrlCurrentFrame(AnimationControl *control);
extern int NNS_G2dGetNewOamManagerInstance(OamManager *manager, u16 first, u16 count,
    u16 firstMatrix, u16 matrixCount, int engine);
extern int NNS_G2dGetUnpackedCellBank(void *file, G2dCellBank **cellBank);
extern int NNS_G2dGetUnpackedPaletteData(G2dBinaryFile *container, void **out);
extern void NNS_G2dInitAnimCallBackFunctor(G2dAnimCallback *callback);
extern void NNS_G2dMapScrToChar256x16Pltt(u16 *dst, int w, int h, int stride, u32 tile, u32 pal);
extern int NNS_G2dResetAnimCtrlState(AnimationControl *control);
extern int NNS_G2dSetAnimCtrlCurrentFrame(AnimationControl *controller, int frame);
extern void NNS_G2dSetCellAnimationSequence(void *animation, const void *sequence);
extern void NNS_G2dSetCellTransferStateRequested(int handle, int source, int size);
extern void NNS_G2dSetImagePaletteLocation(SpritePaletteLocation *palette, int engine, int offset);
extern int NNS_G2dTickAnimCtrl(AnimationControl *control, int step);
extern void NNS_G2dUnpackNAN(void *bank);
extern void NNS_G2dUnpackNCE(G2dCellBank *h);
extern void NNS_G2dUnpackNCL(SpritePalette *palette);
extern void NNSi_G2dSrtcInitControl(G2dSrtControl *control, int type);
extern void NNSi_G2dSrtcSetInitialValue(G2dSrtControl *control);
extern void NNSi_G2dSrtcSetSRTRotZ(G2dSrtControl *srt, unsigned short rotZ);
extern void NNSi_G2dSrtcSetSRTScale(G2dSrtControl *srt, int scaleX, int scaleY);
extern void NNSi_G2dSrtcSetTrans(G2dSrtControl *srt, short x, short y);
extern void NNSi_G2dUnpackNFT(struct G2dBinaryFile *f);
extern void SequenceEdgeHandle_(AnimationControl *control);
extern int SetAnimCtrlCurrentFrameImpl_(AnimationControl *p, unsigned int idx);
/* Use the current cell of the animation. */
extern Sprite *SpriteList_AddAnimation(int engine, CellAnimation *anim, int *position,
    u16 affineIndex, int doubleSize, void *matrix, int order, int priority, int pictureOffset,
    int palette, int mode, int mosaic);

#endif /* GAME_CELL_ANIMATION_H_ */
