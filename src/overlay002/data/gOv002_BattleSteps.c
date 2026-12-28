#include "game/ov002_tables.h"
/* Ov002_ClearFairyBoxLinks takes no arguments and ignores the player in r0. */
extern int Ov002_StartBattlePhase(int);
extern int Ov002_ChooseAttacker(int);
extern int Ov002_ChooseAttackTarget(int);
extern int Ov002_PayMonsterAttackCost(int);
extern int Ov002_PaySpellAttackCosts(int);
extern int Ov002_ResolveAttackDeclaration(int);
extern int Ov002_StartDamageStep(int);
extern int Ov002_ResolveDamageCalculation(int);
extern int Ov002_ResolveBattleDamage(int);
extern int Ov002_TriggerAfterDamageEffects(int);
extern int Ov002_ResolveBattleDestruction(int);
extern int Ov002_FinishAttack(int);
extern int Ov002_EndBattlePhase(int);
extern int Ov002_ClearFairyBoxLinks(void);

Ov002PlayerStep gOv002_BattleSteps[] = {
    Ov002_StartBattlePhase,
    Ov002_ChooseAttacker,
    Ov002_ChooseAttackTarget,
    Ov002_PayMonsterAttackCost,
    Ov002_PaySpellAttackCosts,
    Ov002_ResolveAttackDeclaration,
    Ov002_StartDamageStep,
    Ov002_ResolveDamageCalculation,
    Ov002_ResolveBattleDamage,
    Ov002_TriggerAfterDamageEffects,
    Ov002_ResolveBattleDestruction,
    Ov002_FinishAttack,
    Ov002_EndBattlePhase,
    (Ov002PlayerStep)Ov002_ClearFairyBoxLinks,
    0,
};
