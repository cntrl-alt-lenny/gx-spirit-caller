#ifndef GAME_DISPLAY_TABLES_H_
#define GAME_DISPLAY_TABLES_H_

extern const unsigned short gStoryMenuWindowPalette[16];
extern const unsigned short gTextNibblePixels[16];
extern const unsigned short gTextPalette[16];
extern const int gObjSizeToShape[4][4];
extern const unsigned char gObjMaxSizeShifts[4][4][2];
extern const signed char gObject3dCommandParamCounts[256];
extern const unsigned int gG3dMatColorOwnMasks[8];
extern int gTextureSizeTexels[8];            /* texture sizes in pixels, by their code */
extern int gG3dBillboardRotation[9];
extern int gG3dPrjMapTexMtx[16];

/* Each set of banks takes up to two blocks in units of 0x1000 bytes.
 * secondAddr is zero for a single block. */
typedef struct {
    unsigned short firstAddr, secondAddr, firstBlockSize;
} TextureBankLoad;
extern const TextureBankLoad gGxTextureBankLoadTable[16];

#endif
