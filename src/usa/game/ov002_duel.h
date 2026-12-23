/* game/ov002_duel.h: the state of the running duel, data_ov002_022cf08c.
 *
 * It is one object: func_ov002_021ae6d8 clears all 0x1dc0 bytes of it with one call. Each player's part
 * is 0x868 bytes.
 *
 * Proven: the sizes, and the offset and width of every named member (each is read or written there by
 * matched code). Guessed: the names. "unk" and "pad" members are not understood. */
#ifndef GAME_OV002_DUEL_H_
#define GAME_OV002_DUEL_H_

#include "game/types.h"

/* A card and the copy of it that is in play: `index * 2 + player` numbers the copy. */
typedef struct {
    u32 id : 13;
    u32 player : 1;
    u32 marked : 1;
    u32 unk15 : 6;
    u32 used : 1;
    u32 index : 8;
    u32 unk30 : 2;
} Ov002CardWord;

typedef struct {
    Ov002CardWord card;
    u16 serial;                     /* 0x04: counts up with every card placed */
    u16 value;                      /* 0x06 */
    u16 active;                     /* 0x08 */
    u16 chain;                      /* 0x0a: first entry in Ov002Duel.nodes */
    u32 counter;                    /* 0x0c */
    u32 flags;                      /* 0x10 */
} Ov002Slot;                        /* 0x14 bytes */

typedef struct {
    int lifePoints;
    int nextIndex;                  /* 0x004: number for the next new copy */
    int lastIndex;                  /* 0x008: the last number of the starting cards */
    u32 handCount;                  /* 0x00c */
    u32 deckCount;                  /* 0x010 */
    u32 graveCount;                 /* 0x014 */
    u32 extraCount;                 /* 0x018 */
    u32 removedCount;               /* 0x01c */
    char pad20[0xc];
    int result;                     /* 0x02c: how the player won */
    Ov002Slot slots[12];            /* 0x030 */
    Ov002CardWord hand[80];         /* 0x120 */
    Ov002CardWord deck[80];         /* 0x260 */
    Ov002CardWord extra[30];        /* 0x3a0 */
    Ov002CardWord grave[110];       /* 0x418 */
    Ov002CardWord removed[110];     /* 0x5d0 */
    u16 removedValues[112];         /* 0x788: one for each removed card */
} Ov002Player;                      /* 0x868 bytes */

/* What the duel remembers about one copy of a card. */
typedef struct {
    u16 id : 13;
    u16 count : 2;
    u16 known : 1;
    u16 unk2;
} Ov002CardRecord;

/* One effect that acts on a slot; `next` is the following one in the slot's chain. */
typedef struct {
    u16 pair;
    u16 kind : 4;
    u16 unk2 : 12;
    u16 value;
    u16 next;
} Ov002Node;

typedef struct {
    Ov002Player players[2];
    char pad10d0[0x10];
    int over;                       /* 0x10e0 */
    Ov002CardRecord records[256];   /* 0x10e4: by index * 2 + player */
    Ov002Node nodes[256];           /* 0x14e4 */
    int unk1ce4;
    int serial;                     /* 0x1ce8 */
    int turnPlayer;                 /* 0x1cec */
    int unk1cf0;
    int unk1cf4;
    int phase;                      /* 0x1cf8 */
    int unk1cfc;
    int winner;                     /* 0x1d00 */
    char pad1d04[0xbc];
} Ov002Duel;                        /* 0x1dc0 bytes */

extern Ov002Duel data_ov002_022cf08c;

#endif /* GAME_OV002_DUEL_H_ */
