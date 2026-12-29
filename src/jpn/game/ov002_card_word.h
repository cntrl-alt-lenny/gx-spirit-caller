#ifndef GAME_OV002_CARD_WORD_H_
#define GAME_OV002_CARD_WORD_H_

#include "game/types.h"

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

void Ov002_AddToExtraDeck(int player, const Ov002CardWord *card);
void Ov002_AddToGrave(const Ov002CardWord *card);
int Ov002_AddToHand(int player, const Ov002CardWord *card);
void Ov002_AddToRemoved(const Ov002CardWord *card, int value);
int Ov002_CardWordsEqual(Ov002CardWord *a, Ov002CardWord *b);
void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
void Ov002_DestroyHandCard(int player, int index, const Ov002CardWord *card, int opposing);
void *Ov002_GetCardWord(int player, int area, int index);
void *Ov002_GetCardWordByCopy(int copy);
Ov002CardWord Ov002_MakePuzzleCard(int player, int id);
void Ov002_PlaceCardAt(int player, int area, int value, Ov002CardWord *card);
void Ov002_PutOnBottomOfDeck(int player, const Ov002CardWord *card);
void Ov002_PutOnTopOfDeck(int player, const Ov002CardWord *card);
void Ov002_RemoveCardAt(int player, int kind, int extra);
int Ov002_RemoveDeckCardByWord(int player, Ov002CardWord *value);
int Ov002_RemoveExtraDeckCardByWord(int player, Ov002CardWord *value);
int Ov002_RemoveFromHand(int player, Ov002CardWord *value);
int Ov002_RemoveLastGraveCardByWord(int player, Ov002CardWord *word);
int Ov002_RemoveRemovedCardByWord(int player, Ov002CardWord *card);
void Ov002_SwapCardWords(Ov002CardWord *a, Ov002CardWord *b);
int Ov002_TakeNextCardIndex(int player);

#endif /* GAME_OV002_CARD_WORD_H_ */
