#include "../game/ov002_turn.h"
#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_effects.h"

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
        goto endGroupAfterChange;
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
            Ov002_DestroyBackRow1760Or1765Without173C() || Ov002_TriggerEffectFromCounter(SOUL_ABSORPTION) ||
            Ov002_TriggerMarkedCardEffect(SPRING_OF_REBIRTH) ||
            Ov002_TriggerMarkedCardEffect(BLESSINGS_OF_THE_NILE) ||
            Ov002_TriggerMarkedCardEffect(SPIRIT_S_INVITATION) ||
            Ov002_TriggerMarkedCardEffect(COFFIN_SELLER) ||
            Ov002_TriggerMarkedCardEffect(CYBER_SUMMON_BLASTER) ||
            Ov002_TriggerEffectFromCounter(0x18b2) || Ov002_ClearCard1744Flag5() ||
            Ov002_ApplyGuardPenalty() || Ov002_UpdateCard1810TurnCounter() ||
            Ov002_Trigger17C9AfterPairedDestruction() || Ov002_RecheckReaperDestruction() ||
            Ov002_ApplyDuplicateRule1343() || Ov002_TriggerHarpiesHuntingGround()) {
        goto endGroupAfterChange;
    }
    if (!(TURN.flags & 1)) {
        if (Ov002_RecheckBerserkGorilla() || Ov002_RecheckThunderNyanNyan() ||
                Ov002_RecheckMysticalBeastSerket() || Ov002_DestroyNewerDuplicateMonster(0x158b) ||
                Ov002_DestroyNewerDuplicateMonster(AMAZONESS_TIGER) ||
                Ov002_Destroy1914Without1784()) {
            goto endGroupAfterChange;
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
                    goto endGroupAfterChange;
                }
            }
        }
    }
    if (Ov002_TriggerMarkedCardEffect(BACKFIRE) || Ov002_TriggerMarkedCardEffect(0x186b) ||
            Ov002_TriggerMarkedCardEffect(MAJI_GIRE_PANDA) ||
            Ov002_TriggerMarkedCardEffect(0x1875)) {
        goto endGroupAfterChange;
    }
    Ov002_EndEventGroup();
    TURN.recheckField = 0;
    TURN.recheckCount = 0;
    return 0;
endGroupAfterChange:
    Ov002_EndEventGroup();
    return 1;
}
