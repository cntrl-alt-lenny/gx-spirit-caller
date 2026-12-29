#include "../../game/ov002_tables.h"
#include "../../game/ov002_attack.h"
#include "../../game/ov002_battle.h"
#include "../../game/ov002_choose_targets.h"
#include "../../game/ov002_costs.h"
#include "../../game/ov002_events.h"
#include "../../game/ov002_slot_effects.h"

/* Ov002_ClearFairyBoxLinks takes no arguments and ignores the player in r0. */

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
