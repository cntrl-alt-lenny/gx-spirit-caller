#ifndef GAME_OV002_DUEL_TABLES_H
#define GAME_OV002_DUEL_TABLES_H

typedef struct {
    struct {
        int first, second;
    } byPlayer[2];
} Ov002PairedEvents;

#define SUMMON_MATERIAL_COUNT 3

typedef struct {
    int ids[SUMMON_MATERIAL_COUNT];
} Ov002SummonMaterials;

#include "game/ov002_position.h"

typedef Ov002Point Ov002PilePoint;

typedef struct {
    int v[2];
} Ov002ResultRowPositions;

typedef struct {
    short threshold, factor;
} Ov002DuelBonus;

extern const Ov002PairedEvents gOv002_PairedEventsInit;
extern const Ov002SummonMaterials gOv002_GateGuardianMaterialIds;
extern const Ov002SummonMaterials gOv002_ValkyrionMaterialIds;
extern const Ov002PilePoint gOv002_RemovedPilePositions[2];
extern const Ov002ResultRowPositions gOv002_ResultTouchRowY;
extern const Ov002DuelBonus gOv002_DuelBonuses[];

typedef struct {
    unsigned short group;           /* Values 1 to 4 predict the thresholds. No known reader. */
    unsigned short exp[3];
} Ov002SpiritThresholds;

/* The label at 0x022cc72e falls on levels[0].exp, two bytes into the first record. */
typedef struct {
    char path[28];
    Ov002SpiritThresholds levels[17];
} Ov002PhaseAndLevels;

extern Ov002PhaseAndLevels gOv002_PhaseBarTouchedPath;

#endif
