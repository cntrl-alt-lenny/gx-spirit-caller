#ifndef GAME_OV002_MINI_MONSTER_H_
#define GAME_OV002_MINI_MONSTER_H_

/* Frame counts for the two views of each pose, sorted by visual ID. */
typedef struct {
    short id;
    unsigned char opposingAttack, ownAttack, opposingDefence, ownDefence;
    unsigned short flags;
} MiniMonster;

enum {
    MINI_USE_ATTACK = 1, MINI_FIRST_FRAME = 2,
    MINI_FIXED_ATTACK = 4, MINI_FIXED_DEFENCE = 8,
    MINI_OPPOSING_ATTACK_CYCLE = 16, MINI_OWN_ATTACK_CYCLE = 32,
    MINI_OPPOSING_DEFENCE_CYCLE = 64, MINI_OWN_DEFENCE_CYCLE = 128
};

typedef struct {
    MiniMonster entries[615]; /* 614 searchable entries and the -1 terminator */
    unsigned int pad1338;
} MiniMonsterTable;

extern MiniMonsterTable gMiniMonsterInfos;

#endif
