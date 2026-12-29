/* Recheck lasting card effects as the field changes. */
#ifndef GAME_OV002_RECHECK_H_
#define GAME_OV002_RECHECK_H_

#include "game/types.h"

int Ov002_ApplyDuplicateRule1343(void);
int Ov002_ClearCard1744Flag5(void);
int Ov002_IsCardNegatedByField(int player, int id);
int Ov002_RecheckBerserkGorilla(void);
int Ov002_RecheckConvulsionOfNature(void);
s32 Ov002_RecheckExodiaNecross(void);
int Ov002_RecheckFallingDown(void);
int Ov002_RecheckFieldEffects(void);
int Ov002_RecheckFieldSpell(void);
int Ov002_RecheckGradiusOption(void);
s32 Ov002_RecheckMysticalBeastSerket(void);
int Ov002_RecheckPitchBlackPowerStone(void);
int Ov002_RecheckReaperDestruction(void);
int Ov002_RecheckSlotControl(int player, int slot);
int Ov002_RecheckSlotLinks(int player, int slot);
int Ov002_RecheckThunderNyanNyan(void);
int Ov002_RecheckTrapMonsterZones(void);
void Ov002_RefreshProhibitionExceptions(int player, int slot);
void Ov002_UpdateCastleOfDarkIllusions(int player, int slot, int skip);
void Ov002_UpdateFieldRecords(void);
int Ov002_UpdateMiracleJurassicEgg(void);
void Ov002_UpdatePumpking(int standbyPlayer, int skip);
s32 Ov002_UpdateSilentMagicianLV4(void);
void Ov002_UpdateViserDes(int player, int slot, int skip);

#endif /* GAME_OV002_RECHECK_H_ */
