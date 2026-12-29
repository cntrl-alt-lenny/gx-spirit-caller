#include "../game/ov002_values.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_end_phase.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_effects.h"

int Ov002_EndPhaseDestroyMatchingSlots(int turnPlayer) {
    while (TURN.scanIndex < 2) {
        int id = gOv002_EndPhaseDestroyCardIds[TURN.scanIndex];
        if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, id)) {
            Ov002Effect effect = {0};
            int slotMask;
            effect.id = (u16)id;
            effect.player = (u16)turnPlayer;
            effect.category = 0;
            slotMask = Ov002_GetFittingSlotsInCurrentMode(&effect);
            if (slotMask) {
                Ov002_QueueShowCardEffect(turnPlayer, effect.id);
                Ov002_DestroySlotsBySourceCardId(turnPlayer, effect.id, slotMask);
                TURN.scanIndex++;
                return 0;
            }
        }
        TURN.scanIndex++;
    }
    return 1;
}
