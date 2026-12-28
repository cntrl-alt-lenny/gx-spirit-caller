#include "../game/ov002_effect_steps.h"

extern int Ov002_GetSpellCounterCost(Ov002Effect *effect);
extern void Ov002_FormatDialogNumber(char *destination, const char *format, int value);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, Ov002SlotTest filter);
extern int Ov002_IsOwnSpellCounterSource(Ov002Effect *effect, int side, int idx);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueChangeCappedCounters(int player, int slot, int change);

int Ov002_StartChooseSpellCountersToSpend(Ov002Effect *effect) {
    char buf[256];

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    switch (EFFECTS.startState) {
    case 0:
        Ov002_FormatDialogNumber(buf, (const char *)0x11c, Ov002_GetSpellCounterCost(effect));
        Ov002_ShowPrompt(effect->player, (int)buf);
        effect->targets[2] = Ov002_GetSpellCounterCost(effect);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_StartKind10SlotSelection(effect->player, effect->id, Ov002_IsOwnSpellCounterSource);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            Ov002_QueueChangeCappedCounters(DUEL.selectedPlayer, DUEL.selectedArea + DUEL.selectedIndex, -1);
            effect->targets[2]--;
            if (effect->targets[2] == 0) {
                return 1;
            }
        }
        EFFECTS.startState--;
        return 0;
    }
    return 0;
}
