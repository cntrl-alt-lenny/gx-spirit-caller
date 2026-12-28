#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern const u32 gOv002_EndPhaseDestroyCardIds[2];

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern unsigned int Ov002_DestroySlotsByCardId(int a, int b, int c);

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
                Ov002_DestroySlotsByCardId(turnPlayer, effect.id, slotMask);
                TURN.scanIndex++;
                return 0;
            }
        }
        TURN.scanIndex++;
    }
    return 1;
}
