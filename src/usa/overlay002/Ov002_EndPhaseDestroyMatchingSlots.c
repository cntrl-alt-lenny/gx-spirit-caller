#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern const u32 data_ov002_022c823c[2];

extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern unsigned int func_ov002_021de32c(int, int, int);

int Ov002_EndPhaseDestroyMatchingSlots(int turnPlayer) {
    while (TURN.scanIndex < 2) {
        int id = data_ov002_022c823c[TURN.scanIndex];
        if (Ov002_SlotHasEffect(turnPlayer, PLAYER_EFFECTS, id)) {
            Ov002Effect effect = {0};
            int slotMask;
            effect.id = (u16)id;
            effect.player = (u16)turnPlayer;
            effect.category = 0;
            slotMask = Ov002_GetFittingSlotsInCurrentMode(&effect);
            if (slotMask) {
                Ov002_QueueShowCardEffect(turnPlayer, effect.id);
                func_ov002_021de32c(turnPlayer, effect.id, slotMask);
                TURN.scanIndex++;
                return 0;
            }
        }
        TURN.scanIndex++;
    }
    return 1;
}
