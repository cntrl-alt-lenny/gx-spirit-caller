#include "../game/ov002_effect_steps.h"
#include "game/ov002_screen.h"

extern int Ov002_TributeOwnSlots(int player, int mask);
extern int Ov002_EffectFitsUnmarkedSlot(Ov002Effect *effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_StartScreenCommand(int command, int args, int, int);

int Ov002_StartChooseTwoOrThreeTributes(Ov002Effect *effect) {
    int required = 2;
    int player, area, index;
    Ov002Player *table;
    Ov002Slot *entry;

    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    if (effect->id == BONDING_H2O) {
        required = 3;
    }
    switch (EFFECTS.startState) {
    case 0:
        effect->targets[1] = 0;
        effect->targets[0] = 0;
        effect->targets[2] = 0;
        Ov002_ShowPrompt(effect->player, MSG_CHOOSE_TRIBUTE);
        EFFECTS.startState++;
        return 0;
    case 1:
        Ov002_StartSlotSelection(effect->player, 1, (int)Ov002_EffectFitsUnmarkedSlot);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            player = DUEL.selectedPlayer;
            area = DUEL.selectedArea;
            index = DUEL.selectedIndex;
            table = &DUEL.players[player & 1];
            effect->targets[player] |= 1 << (area + index);
            entry = &table->slots[area + index];
            Ov002_StartScreenCommand(SCREEN_MARK_TRIBUTE, player, area + index, COPY(entry->card));
            effect->targets[2]++;
            if (effect->targets[2] < required) {
                EFFECTS.startState--;
                return 0;
            }
            Ov002_TributeOwnSlots(effect->player, effect->targets[0] | (effect->targets[1] << 16));
            return 1;
        } else {
            EFFECTS.startState = 0;
            Ov002_StartScreenCommand(SCREEN_CLEAR_TRIBUTES, 0, 0, 0);
            return 0;
        }
    }
    return 0;
}
