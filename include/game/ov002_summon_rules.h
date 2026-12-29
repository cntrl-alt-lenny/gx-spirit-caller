/* Check summon permissions, available zones and tribute requirements. */
#ifndef GAME_OV002_SUMMON_RULES_H_
#define GAME_OV002_SUMMON_RULES_H_

#include "ov002_card_word.h"
#include "ov002_effect.h"

int Ov002_CanFlipSummon(int a, int b);
int Ov002_CanPlayerFlipSummon(int player);
int Ov002_CanRemoveSelfForSummon(Ov002Effect *effect);
int Ov002_CanSetMonster(int player);
int Ov002_CanSetSpellOrTrap(int player);
int Ov002_CanSpecialSummon(int player); /* calls Ov002_CanSpecialSummonExceptSource */
int Ov002_CanSpecialSummonCard(int player, int cardId);
int Ov002_CanSpecialSummonExceptSource(int player, int sourceId);
int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
int Ov002_CanSpecialSummonFromRemoved(int player, int cardPlayer, int index);
int Ov002_CanSummonElementalHeroNeoBubbleman(int player, int cardId);
int Ov002_CanSummonGateGuardian(int player);
int Ov002_CanSummonLavaGolem(int player);
int Ov002_CanSummonSourceFromHand(Ov002Effect *effect, Ov002Effect *context);
int Ov002_CanSummonValkyrionTheMagnaWarrior(int player);
int Ov002_CanTribute(int tributingPlayer, int player, int slot);
int Ov002_CanTributeAllOrUseCopyEffect(Ov002Effect *self, Ov002Effect *unusedPrevious);
int Ov002_CanTributeForSummon(int player, int slotPlayer, int slot);
int Ov002_CountTributesForSummon(int player, int cardId, int checkNeededCard);
int Ov002_CountsAsTwoTributes(int summoner, int id, int player, int slot);
int Ov002_GetNormalSummonOrSetMask(int player, int copy);
int Ov002_GetNormalSummonOrSetMaskByMode(int player, int copy, int mode, int option);
int Ov002_GetSpecialSummonMask(int player, int copy);
int Ov002_GetSpecialSummonTributeCount(int cardId);
int Ov002_HasFreeOrTributableMonsterZone(int player, int useGeneralTributeCheck);
int Ov002_IsNormalSummonAllowed(int player);
int Ov002_IsSpecialSummonEffect(Ov002Effect *p);
int Ov002_IsSummonAttributeValueAllowed(int player, int attribute);
int Ov002_IsSummonTypeAllowed(int unused0, int unused1);
int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
int Ov002_PassesRevivalMarkCheck(Ov002CardWord *card);
void Ov002_RecordSummonByRemoval(int id);
int Ov002_SkipTributesForSpecialSummon(void);

#endif /* GAME_OV002_SUMMON_RULES_H_ */
