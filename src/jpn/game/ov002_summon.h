#ifndef GAME_OV002_SUMMON_H_
#define GAME_OV002_SUMMON_H_

#include "ov002_selection.h"
#include "ov002_turn.h"
#include "game/card_ids.h"

#define SUMMON data_ov002_022cd220
enum { CHOOSE_SET, CHOOSE_NORMAL_SUMMON, CHOOSE_SPECIAL_SUMMON };
enum { PLACE_NORMAL_OR_SET = 1, PLACE_FLIP, PLACE_SPECIAL, PLACE_SELECTED_SPECIAL };
enum { SUMMON_ATTACK, SUMMON_DEFENCE, ASK_POSITION };
enum { SUMMON_FLAG_0 = 1, SPECIAL_SUMMON_FLAG = 4, OPPOSING_SIDE = 0x10, FROM_GRAVE = 0x20 };

/* The response window and the later notification use separate event numbers. */
enum {
    EVENT_NORMAL_SUMMON = 6, EVENT_FLIP_SUMMON, EVENT_SPECIAL_SUMMON, EVENT_SET_MONSTER,
    RESPOND_NORMAL_SUMMON = 31, RESPOND_FLIP_SUMMON, RESPOND_SPECIAL_SUMMON
};
typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 slot : 4;
    u32 position : 1;
    u32 faceUp : 1;
    u32 opposingSide : 1;
    u32 flag17 : 1;
    u32 distinct : 2;               /* adjacent repeats count as one tribute */
    u32 : 12;
} Ov002SummonEvent;

/* The same phase byte as SUMMON.phase, accessed through an interior label. */
extern struct {
    u32 phase : 8;
    u32 responseStep : 8;
    u32 : 16;
} data_ov002_022cd238;

#endif /* GAME_OV002_SUMMON_H_ */
