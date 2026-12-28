#include "../game/ov002_effect_steps.h"
#include "game/ov002_extra_cards.h"

extern int Ov002_EffectStillFitsSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_GetSlotSpellCounterCount(int player, int slot);
extern int Ov002_GetUncappedSlotCounterCount(int player, int slot);
extern int Ov002_CountMagicReflectorCounters(int player, int slot);
extern int Ov002_CountCounters1A90(int player, int slot);
extern int Ov002_CountCounters1439(int player, int slot);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);
extern void Ov002_QueueChangeUncappedCounters(int player, int slot, int change);
extern void Ov002_QueueChangeCountersByEffect(int player, int slot, int amount, int effectId);

/* Takes the counters of all five kinds off every slot that fits, the turn player's side first. */
int Ov002_ResolveCounterCleaner(Ov002Effect *effect) {
    int player, slot, i, count;

    for (i = 0; i < 2; i++) {
        player = TURN.turnPlayer ^ i;
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot)) {
                count = Ov002_GetSlotSpellCounterCount(player, slot);
                if (count) {
                    Ov002_QueueChangeCappedCounters(player, slot, -count);
                }
                count = Ov002_GetUncappedSlotCounterCount(player, slot);
                if (count) {
                    Ov002_QueueChangeUncappedCounters(player, slot, -count);
                }
                count = Ov002_CountMagicReflectorCounters(player, slot);
                if (count) {
                    Ov002_QueueChangeCountersByEffect(player, slot, -count, MAGIC_REFLECTOR);
                }
                count = Ov002_CountCounters1A90(player, slot);
                if (count) {
                    Ov002_QueueChangeCountersByEffect(player, slot, -count, 0x1a90);
                }
                count = Ov002_CountCounters1439(player, slot);
                if (count) {
                    Ov002_QueueChangeCountersByEffect(player, slot, -count, 0x1439);
                }
            }
        }
    }
    return 0;
}
