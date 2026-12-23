/* game/ov002_battle.h: the battle that is being worked out, data_ov002_022cd314.
 *
 * It is one object: func_ov002_021ae6d8 clears all 0x130 bytes of it with one call.
 *
 * Proven: the size, and the offset and width of every named member (each is read or written there by
 * matched code). Guessed: the names. "unk" and "pad" members are not understood. */
#ifndef GAME_OV002_BATTLE_H_
#define GAME_OV002_BATTLE_H_

#include "game/types.h"

/* One of the two cards in the battle. */
typedef struct {
    int player;
    int slot;
    int mode;                       /* 0x08: not 0 when the card defends */
    int packed;                     /* 0x0c: the copy of the card, index * 2 + player */
    int id;
    int unk14;
    int unk18;
    int atk;                        /* 0x1c */
    int def;                        /* 0x20 */
    int type;                       /* 0x24 */
    int attr;                       /* 0x28 */
    int destroy;                    /* 0x2c */
    int unk30;
    int unk34;
} Ov002BattleCard;                  /* 0x38 bytes */

typedef struct {
    u32 amount;
    int source, slot;
    int target, targetSlot;
} Ov002BattleDamage;                /* 0x14 bytes */

typedef struct {
    int player;
    int other;
    int direct;                     /* 0x08: the attack goes to the other player */
    int unkc;
    int unk10;
    int unk14;
    int unk18;
    int slot;                       /* 0x1c */
    int otherSlot;                  /* 0x20 */
    int unk24;
    int packed;                     /* 0x28: the attacking copy, index * 2 + player */
    Ov002BattleCard sides[2];       /* 0x2c */
    Ov002BattleDamage damage[2];    /* 0x9c */
    char padc4[0x6c];
} Ov002Battle;                      /* 0x130 bytes */

extern Ov002Battle data_ov002_022cd314;

#endif /* GAME_OV002_BATTLE_H_ */
