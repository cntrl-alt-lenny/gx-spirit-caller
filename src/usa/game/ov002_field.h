#ifndef GAME_OV002_FIELD_H_
#define GAME_OV002_FIELD_H_

#include "game/ov002_areas.h"
#include "ov002_duel.h"

enum { DRAW_PHASE = 0, STANDBY_PHASE, MAIN_PHASE_1, BATTLE_PHASE, MAIN_PHASE_2, END_PHASE };

enum {
    SLOT_ATTACK_USED = 0x400000,
    SLOT_SECOND_ATTACK_USED = 0x800000,
    SLOT_POSITION_CHANGE_BLOCKED = 0x200000,
    SLOT_SET_THIS_TURN = 0x100000
};

/* A bit of slots[PLAYER_EFFECTS].flags: this turn's Normal Summon or Set is used. */
#define PLAYER_SUMMON_USED_BIT 17

#define DUEL gOv002_Duel
#define SLOT(p, s) (DUEL.players[(p) & 1].slots[s])
#define COPY(word) ((word).index * 2 + (word).player)
#define COPY_AT(entry) COPY(*(entry))
#define EFFECT_ACTIVE(face, flags) \
    (((face) & ~(((flags) >> 6) & 1)) & ~((((flags) >> 1) | ((flags) >> 2)) & 1))

#endif /* GAME_OV002_FIELD_H_ */
