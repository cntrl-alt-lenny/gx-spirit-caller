#include "../game/ov002_effect_steps.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_queue.h"

/*
 * Ov002_GetSlotSpellCounterCount  the counters on that card
 * Ov002_QueueChangeCappedCounters  adds or removes counters
 */

/* Asks how many counters to pay, from the lowest number for which a slot fits. The computer pays
 * all of them. The amount stays in targets[2] for the slot test. */
int Ov002_StartChooseSpellCounterAmount(Ov002Effect *effect) {
    int amount;
    int available;

    switch (EFFECTS.startState) {
    case 0:
        available = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);
        for (amount = 1; amount < available; amount++) {
            effect->targets[2] = amount;
            if (Ov002_CountFittingSlots(effect) != 0) {
                break;
            }
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = available;
        } else {
            Ov002_AskForNumber(0x13d, 0x13e, amount, available);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        effect->targets[2] = DUEL.dialogResult;
        Ov002_QueueChangeCappedCounters(effect->player, effect->slot, -DUEL.dialogResult);
        return 1;
    default:
        return 1;
    }
}
