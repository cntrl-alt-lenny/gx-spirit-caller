/* Run effects that expire or take effect in the End Phase. */
#ifndef GAME_OV002_END_PHASE_H_
#define GAME_OV002_END_PHASE_H_

#include "game/types.h"

int Ov002_EndInterdimensionalMatterTransporter(int turnPlayer);
int Ov002_EndPhaseBottomlessShiftingSand(int turnPlayer);
int Ov002_EndPhaseCard4559(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard4919(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard5181(int player);
int Ov002_EndPhaseCard5255(int turnPlayer);
int Ov002_EndPhaseCard5699(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard5700(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard5822(int turnPlayer);
int Ov002_EndPhaseCard5825(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard5974(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6198(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6332(int turnPlayer);
int Ov002_EndPhaseCard6514(int unused, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6592(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6720(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6829(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseCard6858(int turnPlayer);
int Ov002_EndPhaseCheckPlayerEffects(u32 turnPlayer);
int Ov002_EndPhaseClearPairedEffects(u32 turnPlayer);
int Ov002_EndPhaseCrushCardVirus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseDeckDevastationVirus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseDestinyBoard(int turnPlayer);
int Ov002_EndPhaseDestroyMatchingSlots(int turnPlayer);
int Ov002_EndPhaseEctoplasmer(int unused, int unused1, int unused2, int unused3);
int Ov002_EndPhaseFakeHero(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseFinalCountdown(int side);
int Ov002_EndPhaseHeliosDuoMegistus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseHeliosTrisMegistus(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseHumanWaveTactics(int unused, int unused1, int unused2, int unused3);
int Ov002_EndPhaseInfiniteDismissal(int turnPlayer);
int Ov002_EndPhaseInsectQueen(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseLabyrinthOfNightmare(int unused, int unused1, int unused2, int unused3);
int Ov002_EndPhaseLevelMonsters(void);
int Ov002_EndPhaseLimiterRemoval(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseLittleWinguard(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhasePikerusSecondSight(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseReturnOfTheDoomed(int turnPlayer);
int Ov002_EndPhaseRoyalWritOfTaxation(int turnPlayer);
int Ov002_EndPhaseSatelliteCannon(int turnPlayer, int unused1, int unused2, int unused3);
int Ov002_EndPhaseSpiritMonsters(int turnPlayer);
int Ov002_EndPhaseStrikeNinja(int turnPlayer);
int Ov002_EndPhaseSuperRejuvenation(int turnPlayer);
int Ov002_EndPhaseTheFirstSarcophagus(int turnPlayer);
int Ov002_EndPhaseTwoManCellBattle(u32 turnPlayer);
int Ov002_EndPhaseWildNaturesRelease(int turnPlayer, int unused1, int unused2, int unused3);
void Ov002_ExpirePhaseLinks(void);
void Ov002_ExpireTurnEffects(void);
int Ov002_ReturnEndPhaseMonsters(u32 turnPlayer, u16 effectId);
int Ov002_UpdateEndPhaseTurnCounter(int player, int effectId, int duration);

#endif /* GAME_OV002_END_PHASE_H_ */
