#include "../../game/gs_key_names.h"

extern char gGsKeyNameEmpty[], gGsKeyNameHostName[], gGsKeyNameGameName[], gGsKeyNameGameVer[];
extern char gGsKeyNameHostPort[], gGsKeyNameMapName[], gGsKeyNameGameType[], gGsKeyNameGameVariant[];
extern char gGsKeyNameNumPlayers[], gGsKeyNameNumTeams[], gGsKeyNameMaxPlayers[], gGsKeyNameGameMode[];
extern char gGsKeyNameTeamPlay[], gGsKeyNameFragLimit[], gGsKeyNameTeamFragLimit[];
extern char gGsKeyNameTimeElapsed[], gGsKeyNameTimeLimit[], gGsKeyNameRoundTime[];
extern char gGsKeyNameRoundElapsed[], gGsKeyNamePassword[], gGsKeyNameGroupId[];
extern char gGsKeyNamePlayerPrefix[], gGsKeyNameScorePrefix[], gGsKeyNameSkillPrefix[];
extern char gGsKeyNamePingPrefix[], gGsKeyNameTeamPrefix[], gGsKeyNameDeathsPrefix[];
extern char gGsKeyNamePidPrefix[], gGsKeyNameTeamT[], gGsKeyNameScoreT[];

/* The names of the keys by number. GsReport_RegisterKeyName adds more from 50 on. */
char *gGsKeyNames[254] = {
    gGsKeyNameEmpty, gGsKeyNameHostName, gGsKeyNameGameName, gGsKeyNameGameVer,
    gGsKeyNameHostPort, gGsKeyNameMapName, gGsKeyNameGameType, gGsKeyNameGameVariant,
    gGsKeyNameNumPlayers, gGsKeyNameNumTeams, gGsKeyNameMaxPlayers, gGsKeyNameGameMode,
    gGsKeyNameTeamPlay, gGsKeyNameFragLimit, gGsKeyNameTeamFragLimit, gGsKeyNameTimeElapsed,
    gGsKeyNameTimeLimit, gGsKeyNameRoundTime, gGsKeyNameRoundElapsed, gGsKeyNamePassword,
    gGsKeyNameGroupId, gGsKeyNamePlayerPrefix, gGsKeyNameScorePrefix, gGsKeyNameSkillPrefix,
    gGsKeyNamePingPrefix, gGsKeyNameTeamPrefix, gGsKeyNameDeathsPrefix, gGsKeyNamePidPrefix,
    gGsKeyNameTeamT, gGsKeyNameScoreT,
};
