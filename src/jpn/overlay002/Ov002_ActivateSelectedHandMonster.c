#include "../game/ov002_turn.h"
#include "../game/ov002_chain.h"

extern void Ov002_PlaceSelectedSpellOrTrap(int activate, int reply, void *previous);
extern void Ov002_PayChainEnergyCost(int player);
extern void Ov002_AppendChainReply(u32 trigger, int copy, void *previous);
extern void Ov002_QueueEffectForEvent(u32 trigger, int copy);

void Ov002_ActivateSelectedHandMonster(int previous) {
    if ((u32)TURN.selectedId == COCOON_OF_EVOLUTION) {
        Ov002_PlaceSelectedSpellOrTrap(1, 0, 0);
        return;
    }
    EFFECTS.suppressEvents = 1;
    Ov002_PayChainEnergyCost(TURN.selectedPlayer);
    if (previous != 0) {
        Ov002_AppendChainReply((((u32)TURN.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                                       ((u32)TURN.selectedId & 0xffff),
                (u32)TURN.selectedCopy & 0xffff, (void *)previous);
    } else {
        Ov002_QueueEffectForEvent((((u32)TURN.selectedPlayer << 31) & 0x80000000) | 0x4e0000 |
                                          ((u32)TURN.selectedId & 0xffff),
                (u32)TURN.selectedCopy & 0xffff);
    }
    TURN.selectionDone = 0;
}
