#ifndef GAME_OV002_CARD_WORD_H_
#define GAME_OV002_CARD_WORD_H_

#include "types.h"

/* A card and the copy of it that is in play: `index * 2 + player` numbers the copy. */
typedef struct Ov002CardWord {
    union {
        struct {
            u32 id : 13;
            u32 player : 1;
            u32 marked : 1;
            u32 unk15 : 2;
            u32 battleDestructionMark : 1;
            u32 opposingEffect : 1;
            u32 destroyed : 1;
            u32 fromEarlierTurn : 1;
            u32 used : 1;
            u32 index : 8;
            u32 unk30 : 2;
        };
        struct { u32 : 15, moveMarks : 2, : 15; };
        u32 raw;
    };
} Ov002CardWord;

#endif /* GAME_OV002_CARD_WORD_H_ */
