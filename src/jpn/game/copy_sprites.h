#ifndef GAME_COPY_SPRITES_H_
#define GAME_COPY_SPRITES_H_

typedef void CopySprites(const void *src, unsigned int offset, unsigned int size);
extern CopySprites *gNNS_G2dCopySpriteFuncs[5];

#endif
