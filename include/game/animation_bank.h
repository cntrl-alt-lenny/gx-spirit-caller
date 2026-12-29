#ifndef GAME_ANIMATION_BANK_H_
#define GAME_ANIMATION_BANK_H_

#include "game/animation_data.h"

/* GetUnpackedAnimBankImpl_ returns the same block after UnpackNAN fixes its offsets. */
typedef struct AnimationBank {
    unsigned short count, unk2;
    union {
        G2dAnimSequence *sequences;
        int sequenceOffset; /* relative to the bank before unpacking */
    };
    int frames;
    int contents;
    int unk10;
    int extended; /* zero when there is no extended block */
} AnimationBank;

#endif /* GAME_ANIMATION_BANK_H_ */
