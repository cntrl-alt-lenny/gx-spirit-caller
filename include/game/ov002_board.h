#ifndef GAME_OV002_BOARD_H_
#define GAME_OV002_BOARD_H_

#include "types.h"

/* PILE_VIEWS: one for each area from EXTRA_DECK to REMOVED. */
enum { HAND_WINDOW = 8, PILE_VIEWS = 4, CARD_MOVE_TICKS = 8, HAND_SHUFFLE_TICKS = 16 };

/* The low halfword passed to the screen for a move or change of position. */
typedef struct {
    u16 player : 1;
    u16 area : 5;
    u16 index : 8;
    u16 faceUp : 1;
    u16 battlePosition : 1;
} Ov002BoardLocation;

typedef struct Ov002BoardCard {
    s8 active;
    s8 extraRotation;
    s8 angle;                   /* 32 steps per turn */
    s8 flip;
    short moveTicks;
    short x, y;
    Ov002BoardLocation location; /* 0x0a */
    int cardId;
    int flashTicks;
} Ov002BoardCard;               /* 0x14 */

typedef struct Ov002HandView {
    Ov002BoardCard cards[HAND_WINDOW];
    int player;                 /* 0xa0 */
    int count;
    int first;
    int arrowHold;  /* Negative for the previous card. */
    int previousHold;
    int shuffleTicks;
    int highlightedArrow;
    u32 revealed[4];            /* 0xbc, indexed by absolute hand index */
} Ov002HandView;                /* 0xcc */

typedef struct Ov002PileView {
    Ov002BoardCard top, second;
    Ov002BoardLocation location;
    short count;
} Ov002PileView;                /* 0x2c */

typedef struct Ov002BoardEntries {
    Ov002BoardCard field[2][11];
    Ov002BoardCard extra[2][5]; /* 0x1b8: a second card for each monster slot */
    Ov002PileView piles[2][PILE_VIEWS]; /* 0x280 */
    Ov002HandView hands[2];     /* 0x3e0 */
} Ov002BoardEntries;

enum { SPRITE_EFFECT_SLOTS = 16, SMALL_CARD_SLOTS = 53, SMALL_CARD_BACK = 0x12800 };

typedef struct Ov002SpriteEffect {
    struct Script *script;
    int effectId;
} Ov002SpriteEffect;

/* The whole of gOv002_SpriteEffects: the slots and one word behind them. */
typedef struct Ov002SpriteEffects {
    Ov002SpriteEffect slots[SPRITE_EFFECT_SLOTS];
    int unk80;
} Ov002SpriteEffects;
extern Ov002SpriteEffects gOv002_SpriteEffects;
extern int gOv002_CardRotationAffines[2];

extern struct Script *Ov002_StartSpriteEffect(Ov002SpriteEffect *slots, int effectId, unsigned int packed,
        const void *firstPosition, const void *secondPosition);

typedef struct Ov002SmallCardCache {
    int cardIds[SMALL_CARD_SLOTS];
    int ages[SMALL_CARD_SLOTS];
} Ov002SmallCardCache;

void Ov002_AddCardToHandView(Ov002HandView *hand, Ov002BoardCard *src);
void Ov002_AddCardToPileView(Ov002PileView *pile, Ov002BoardCard *src, int onTop);
void Ov002_AgeSmallCardPictures(Ov002SmallCardCache *cache);
int Ov002_AreBoardCardsAnimating(Ov002BoardEntries *board);
void Ov002_ChangeBoardCardPosition(void *board, Ov002BoardLocation *location);
void Ov002_ClearSpriteEffectSlot(Ov002SpriteEffect *slot);
void Ov002_DrawAllBoardCards(Ov002BoardEntries *entries);
void Ov002_DrawBoardCard(Ov002BoardCard *card);
void Ov002_DrawHand(Ov002HandView *hand);
void Ov002_DrawPile(Ov002PileView *pile);
Ov002BoardCard *Ov002_FetchBoardCardEntry(
        Ov002BoardEntries *board, int player, int area, int index);
void Ov002_FinishCardMove(Ov002BoardCard *card);
int Ov002_GetCardAnimationBusyValue(Ov002BoardCard *card);
int Ov002_GetHandIndexAtX(Ov002HandView *hand, int x);
int Ov002_HitTestHand(Ov002HandView *hand, int x, int y);
void Ov002_InitBoardCard(Ov002BoardCard *card, int cardId, Ov002BoardLocation *location);
void Ov002_InitHandView(Ov002HandView *hand, int player);
void Ov002_InitPileView(Ov002PileView *pile, int player, int area);
void Ov002_InitSpriteEffects(Ov002SpriteEffects *effects);
int Ov002_IsHandAnimating(Ov002HandView *hand);
int Ov002_IsHandIndexInView(Ov002HandView *hand, int index);
int Ov002_IsPileAnimating(Ov002PileView *pile);
void Ov002_LoadHandArrows(void);
void Ov002_LoadPileSprites(void);
int Ov002_LoadSmallCardBack(
        Ov002SmallCardCache *cache, const void *unused1, int unused2, int unused3);
int Ov002_LoadSmallCardTiles(Ov002SmallCardCache *cache, int tileSlot, int cardId);
void Ov002_PrepareCardRotations(void);
void Ov002_RefreshHandView(Ov002HandView *hand, int index, int clearRevealed);
void Ov002_RefreshPileView(Ov002PileView *pile);
void Ov002_RemoveCardFromHandView(Ov002HandView *hand, int index);
void Ov002_RemoveCardFromPileView(Ov002PileView *pile);
void Ov002_RevealHandView(Ov002HandView *hand, int reveal);
int Ov002_ScrollHandToCard(Ov002HandView *hand, int index);
Ov002BoardCard *Ov002_ScrollToHandCardEntry(Ov002HandView *hand, int index);
void Ov002_SwapBoardCards(
        Ov002BoardEntries *board, Ov002BoardLocation *src, Ov002BoardLocation *dst);
void Ov002_UpdateBoardCard(Ov002BoardCard *card);
void Ov002_UpdateHandView(Ov002HandView *hand);
void Ov002_UpdatePileView(Ov002PileView *pile);
void Ov002_UpdateSpriteEffects(Ov002SpriteEffect *slot);

extern Ov002SmallCardCache gOv002_SmallCardCache;
extern Ov002HandView gOv002_HandViews[2];
extern Ov002PileView gOv002_PileViews[2][PILE_VIEWS];

#endif /* GAME_OV002_BOARD_H_ */
