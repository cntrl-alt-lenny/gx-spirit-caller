#ifndef GAME_OV002_TABLES_H
#define GAME_OV002_TABLES_H

extern const int gOv002_FreeMonsterZoneOrder[5];
extern const int gOv002_SpellZoneSearchOrder[5];
extern const int gOv002_StrayLambsTokens[2];
extern const int gOv002_ScapegoatTokenIds[4];

extern char *const gOv002_MenuButtonNames[5];
extern char *const gOv002_ActAndOperatingPaths[2];
extern char *gOv002_BannerPictureNames[6];
extern char *gOv002_DialogBasePaths[6];
extern char *gOv002_FieldFileNames[49];
extern char *gOv002_PhaseBannerNames[6];

/* The ARM callers supply only the player in r0. */
typedef int (*Ov002PlayerStep)(int player);
extern const Ov002PlayerStep gOv002_StandbyPhaseRepeatedSteps[];
extern const Ov002PlayerStep gOv002_StandbyPhaseSteps[];
extern Ov002PlayerStep gOv002_BattleSteps[];
extern const Ov002PlayerStep gOv002_EndPhaseSteps[];
extern const Ov002PlayerStep gOv002_EndPhaseRepeatedHandlers[];
extern const Ov002PlayerStep gOv002_EndPhaseStep20Handlers[5];

#endif
