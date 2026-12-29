#ifndef GAME_OV002_DUEL_INFO_H_
#define GAME_OV002_DUEL_INFO_H_

typedef struct {
    union { int unk0, randomSeed; };
    int localPlayer;
    int playerType[2];
    int startingPlayer;             /* 0x10: as gSharedState.firstPlayer */
    char pad14[0x210];
    int winner;
    int result;
} Ov002DuelInfo;

extern Ov002DuelInfo gOv002_DuelInfo;

#endif
