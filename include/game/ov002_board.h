#ifndef GAME_OV002_BOARD_H_
#define GAME_OV002_BOARD_H_

#include "types.h"

enum { HAND_WINDOW = 8, CARD_MOVE_TICKS = 8, HAND_SHUFFLE_TICKS = 16 };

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
    union { int unkAC, arrowHold; };  /* Negative for the previous card. */
    union { int unkB0, previousHold; };
    int shuffleTicks;
    union { int unkB8, highlightedArrow; };
    u32 revealed[4];            /* 0xbc, indexed by absolute hand index */
} Ov002HandView;                /* 0xcc */

typedef struct Ov002PileView {
    Ov002BoardCard top, second;
    Ov002BoardLocation location;
    short count;
} Ov002PileView;                /* 0x2c */

typedef struct Ov002BoardEntries {
    Ov002BoardCard field[2][11];
    Ov002BoardCard extra[2][5]; /* 0x1b8 */
    Ov002PileView piles[2][4];  /* 0x280 */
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

#endif /* GAME_OV002_BOARD_H_ */
