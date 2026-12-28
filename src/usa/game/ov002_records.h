#ifndef GAME_OV002_RECORDS_H_
#define GAME_OV002_RECORDS_H_

#include "game/types.h"

/* The original treats IDs below 53 as counters and subtracts 54 for a bit index.
 * No meaning is assumed for the gap at 53. */
enum { RECORD_COUNTERS = 53, FIRST_RECORD_BIT = 54 };
enum {
    RECORD_PEAK_ATTACK = 0,
    RECORD_SPELL_COUNT = 31,
    RECORD_OTHER_TURN_SPELL_ICON_5,
    RECORD_TRAP_COUNT,
    RECORD_OPPOSING_TRAP_ICON_1,
    RECORD_USED_SPELL = 57,
    RECORD_USED_TRAP,
    RECORD_THREE_SAME_NAME,
    RECORD_FULL_MONSTER_ROW,
    RECORD_OPPOSING_ZONES_UNUSABLE
};

extern int gOv002_DuelRecordCounters[];
extern u32 gOv002_DuelRecordBits[];
int Ov002_GetDuelRecord(int id);
void Ov002_SetDuelRecord(int id, int value);
void Ov002_UpdateDuelRecordMax(int id, int value);
void Ov002_AddToDuelRecord(int id, int amount);

#endif /* GAME_OV002_RECORDS_H_ */
