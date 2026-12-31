/* Interior labels in the duel players. Each row advances by one player. */
#ifndef GAME_OV002_PLAYER_FIELDS_H_
#define GAME_OV002_PLAYER_FIELDS_H_

#include "ov002_slot_rows.h"

typedef struct {
    u32 value;
    char pad4[sizeof(Ov002Player) - sizeof(u32)];
} Ov002PlayerWord;

typedef struct {
    u16 battlePosition;
    char pad2[sizeof(Ov002Slot) - sizeof(u16)];
} Ov002SlotPosition;

typedef struct {
    Ov002SlotPosition slots[12];
    char padF0[sizeof(Ov002Player) - 12 * sizeof(Ov002Slot)];
} Ov002PositionRow;

typedef struct {
    u32 value;
    char pad4[sizeof(Ov002Slot) - sizeof(u32)];
} Ov002SlotWord;

typedef struct {
    Ov002SlotWord cells[12];
    char padF0[sizeof(Ov002Player) - 12 * sizeof(Ov002Slot)];
} Ov002SlotWordRow;

/* Extra deck count used by Ov002_AddToExtraDeck. */
extern Ov002PlayerWord gOv002_Duel_ExtraCount[];

/* graveCount of the first player */
extern Ov002PlayerWord gOv002_Duel_GraveCount[];
/* handCount of the first player */
extern Ov002PlayerWord gOv002_HandCounts[];
/* First slot's battle position. */
extern Ov002PositionRow gOv002_Duel_BattlePosition[];
/* The first slot's counter. */
extern Ov002SlotWordRow gOv002_Duel_SlotCounter[];
/* Interior label for the flags of the player effect slot. */
extern Ov002PlayerWord gOv002_Duel_PlayerFlags[];
/* deckCount of player 0. As with the other counts here, the original loads this address by itself
 * where it could count from the player; the plain member gives other code there. */
extern Ov002PlayerWord gOv002_Duel_DeckCount[];

#endif
