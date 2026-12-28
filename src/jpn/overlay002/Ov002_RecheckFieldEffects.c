#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_UpdateDisabledSlotEffects(void);
extern int Ov002_RecheckFieldSpell(void);
extern int Ov002_RecheckBattlePositions(void);
extern int Ov002_SendMarkedMonstersToGrave12FB(void);
extern int Ov002_ApplyMagicalThorn(void);
extern int Ov002_ApplyDuplicateRule1343(void);
extern int Ov002_ApplySkullInvitation(void);
extern int Ov002_RecheckThunderNyanNyan(void);
extern int Ov002_TriggerCardOfSafeReturn(void);
extern int Ov002_ApplySolemnWishes(void);
extern int Ov002_ApplyFirePrincess(void);
extern int Ov002_RecheckTrapMonsterZones(void);
extern int Ov002_RecheckMysticalBeastSerket(void);
extern int Ov002_Destroy1914Without1784(void);
extern int Ov002_ApplyFatalAbacus(void);
extern int Ov002_RecheckGradiusOption(void);
extern int Ov002_ApplyCrushCardVirus(void);
extern int Ov002_ApplyDeckDevastationVirus(void);
extern int Ov002_ApplyGuardPenalty(void);
extern int Ov002_RecheckConvulsionOfNature(void);
extern int Ov002_RecheckReaperDestruction(void);
extern int Ov002_RecheckPitchBlackPowerStone(void);
extern int Ov002_RecheckExodiaNecross(void);
extern int Ov002_RecheckFallingDown(void);
extern int Ov002_DestroyBackRowWithout173C(void);
extern int Ov002_RecheckBerserkGorilla(void);
extern int Ov002_Trigger17C9ForPairedEvents(void);
extern int Ov002_ClearCard1744Flag5(void);
extern int Ov002_UpdateSilentMagicianLV4(void);
extern int Ov002_UpdateCard1810TurnCounter(void);
extern int Ov002_TriggerHarpiesHuntingGround(void);
extern int Ov002_UpdateMiracleJurassicEgg(void);
extern void Ov002_UpdateFieldRecords(void);
extern int Ov002_ShouldOpenHand(int player);
extern int Ov002_RecheckSlotControl(int player, int slot);
extern int Ov002_RecheckSlotLinks(int player, int slot);
extern void Ov002_ConvertControlLinks(int player, int slot);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueHandShuffle(int player);
extern void Ov002_BeginEventGroupKeepingEvents(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_TriggerEffectFromCounter(int cardId);
extern int Ov002_TriggerMarkedCardEffect(int cardId);
extern void Ov002_UpdatePumpking(int standbyPlayer, int skip);
extern int Ov002_DestroyNewerDuplicateMonster(int id);

/* A change interrupts the pass. Clear the request only after every check has run. */
int Ov002_RecheckFieldEffects(void) {
    int player, pass, slot;
    char *entry, *cursor;

    if (TURN.recheckField == 0) {
        return 0;
    }
    Ov002_UpdateFieldRecords();
    if (TURN.linked != 0 && PLAYER_TYPE[TURN.turnPlayer] == REMOTE_PLAYER) {
        return 0;
    }
    Ov002_BeginEventGroupKeepingEvents();
    if (Ov002_UpdateDisabledSlotEffects() || Ov002_RecheckFieldSpell() || Ov002_RecheckBattlePositions()) {
        goto cleanup;
    }
    Ov002_UpdatePumpking(-1, 0);
    if (Ov002_ApplyCrushCardVirus() || Ov002_ApplyDeckDevastationVirus() ||
            Ov002_UpdateSilentMagicianLV4() || Ov002_UpdateMiracleJurassicEgg() ||
            Ov002_RecheckConvulsionOfNature() || Ov002_ApplySolemnWishes() ||
            Ov002_ApplyMagicalThorn() || Ov002_ApplySkullInvitation() || Ov002_ApplyFatalAbacus() ||
            Ov002_ApplyFirePrincess() || Ov002_TriggerCardOfSafeReturn() ||
            Ov002_SendMarkedMonstersToGrave12FB() || Ov002_RecheckTrapMonsterZones() ||
            Ov002_RecheckGradiusOption() || Ov002_RecheckPitchBlackPowerStone() ||
            Ov002_RecheckExodiaNecross() || Ov002_RecheckFallingDown() ||
            Ov002_DestroyBackRowWithout173C() || Ov002_TriggerEffectFromCounter(SOUL_ABSORPTION) ||
            Ov002_TriggerMarkedCardEffect(SPRING_OF_REBIRTH) ||
            Ov002_TriggerMarkedCardEffect(BLESSINGS_OF_THE_NILE) ||
            Ov002_TriggerMarkedCardEffect(SPIRIT_S_INVITATION) ||
            Ov002_TriggerMarkedCardEffect(COFFIN_SELLER) ||
            Ov002_TriggerMarkedCardEffect(CYBER_SUMMON_BLASTER) ||
            Ov002_TriggerEffectFromCounter(0x18b2) || Ov002_ClearCard1744Flag5() ||
            Ov002_ApplyGuardPenalty() || Ov002_UpdateCard1810TurnCounter() ||
            Ov002_Trigger17C9ForPairedEvents() || Ov002_RecheckReaperDestruction() ||
            Ov002_ApplyDuplicateRule1343() || Ov002_TriggerHarpiesHuntingGround()) {
        goto cleanup;
    }
    if (!(TURN.flags & 1)) {
        if (Ov002_RecheckBerserkGorilla() || Ov002_RecheckThunderNyanNyan() ||
                Ov002_RecheckMysticalBeastSerket() || Ov002_DestroyNewerDuplicateMonster(0x158b) ||
                Ov002_DestroyNewerDuplicateMonster(AMAZONESS_TIGER) ||
                Ov002_Destroy1914Without1784()) {
            goto cleanup;
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        if (Ov002_ShouldOpenHand(player)) {
            Ov002_QueueSetHandOpen(player, 1);
        } else {
            Ov002_QueueSetHandOpen(player, 0);
            if ((SLOT(player, PLAYER_EFFECTS).flags >> 2) & 1) {
                Ov002_QueueHandShuffle(player);
            }
        }
    }
    for (pass = 0; pass < 2; pass++) {
        player = TURN.turnPlayer ^ pass;
        cursor = ROW_BYTES(player);
        entry = (char *)&CURSOR_SLOT(cursor);
        for (slot = 0; slot < MONSTER_SLOTS;
                slot++, entry += sizeof(Ov002Slot), cursor += sizeof(Ov002Slot)) {
            if (((Ov002CardWord *)entry)->id) {
                if (CURSOR_SLOT(cursor).faceUp == 0) {
                    Ov002_ConvertControlLinks(player, slot);
                }
                if (Ov002_RecheckSlotLinks(player, slot) || Ov002_RecheckSlotControl(player, slot)) {
                    goto cleanup;
                }
            }
        }
    }
    if (Ov002_TriggerMarkedCardEffect(BACKFIRE) || Ov002_TriggerMarkedCardEffect(0x186b) ||
            Ov002_TriggerMarkedCardEffect(MAJI_GIRE_PANDA) ||
            Ov002_TriggerMarkedCardEffect(0x1875)) {
        goto cleanup;
    }
    Ov002_EndEventGroup();
    TURN.recheckField = 0;
    TURN.recheckCount = 0;
    return 0;
cleanup:
    Ov002_EndEventGroup();
    return 1;
}
