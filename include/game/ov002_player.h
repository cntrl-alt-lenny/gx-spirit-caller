/* One player's side of the duel, data_ov002_022cf16c[2] (0x868 bytes each). func_ov002_021ae7b8 clears
 * both with the rest of the duel state. Proven: the record size, and the offset and width of every named
 * member. The names are guesses from the use; "unk" and "pad" members are not used by C with this type yet. */
#ifndef GAME_OV002_PLAYER_H_
#define GAME_OV002_PLAYER_H_

typedef struct {
    unsigned int id:13, unk13:1, unk14:8, unk22:8, unk30:2;
} Ov002CardWord;

typedef struct {
    Ov002CardWord card;
    unsigned short unk4, unk6;
    unsigned short active;          /* 0x08 */
    unsigned short unka;
    int unkc, unk10;
} Ov002Slot;                        /* 0x14 bytes */

typedef struct {
    int lifePoints;
    int unk4, unk8;
    int handCount;                  /* 0x00c */
    char pad10[0x20];
    Ov002Slot slots[12];            /* 0x030 */
    Ov002CardWord hand[80];         /* 0x120; the next label is at 0x260 */
    char pad260[0x608];
} Ov002Player;                      /* 0x868 bytes */

extern Ov002Player data_ov002_022cf16c[2];

#endif /* GAME_OV002_PLAYER_H_ */
