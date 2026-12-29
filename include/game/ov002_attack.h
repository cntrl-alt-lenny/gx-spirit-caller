/* Check when and where a monster may attack. */
#ifndef GAME_OV002_ATTACK_H_
#define GAME_OV002_ATTACK_H_

int Ov002_CanAttack(int player, int slot, int mode);
int Ov002_CanAttackDirectlyWithoutBlockers(int player, int slot);
int Ov002_CanAttackMonster(
        int player, int slot, int targetPlayer, int targetSlot, int checkRestrictions);
int Ov002_CanDeclineAttackReplay(int player, int slot);
int Ov002_CanFinishAttacking(int player);
int Ov002_CanLeaveBattleForEndPhase(int player);
int Ov002_CanStillEnterBattlePhase(int player);
int Ov002_CountAttackTargets(int a, int b);
int Ov002_FilterAttackTarget(int player, int area, int index);
int Ov002_FinishAttack(int player);
int Ov002_GetDirectAttackEffectMode(int player, int slot, int includeOwn);
int Ov002_HasAttackOption(int player, int slot, int mode);
int Ov002_HasDirectAttackBlocker(int player);
int Ov002_HasNoAttacksLeft(int player, int slot);
int Ov002_HasPiercingDamage(int player, int slot);
int Ov002_IsBattlePhaseAllowed(int player);
int Ov002_IsBattlePhaseSkipped(int player);
int Ov002_PassesAttackRestrictions(int player, int slot, int declaring);
int Ov002_PassesDirectAttackRestrictions(int player, int slot);
int Ov002_RecheckAttackChoices(void);
void Ov002_RecordSlotAttack(int player, int slot);
int Ov002_ResolveAttackDeclaration(int player);

#endif /* GAME_OV002_ATTACK_H_ */
